// Resonance • single-thread SIMD kernels, no libc. All matrices are batch × channels.
#include <wasm_simd128.h>
typedef float V __attribute__((vector_size(16),aligned(4)));
typedef signed char i8;
typedef unsigned short u16;
extern float expf(float);
extern float tanhf(float);
static inline float sum(V v){return (v[0]+v[1])+(v[2]+v[3]);}
static inline V load(const float*x){return (V)wasm_v128_load(x);}
static inline void store(float*x,V v){wasm_v128_store(x,(v128_t)v);}
static inline V unpack(v128_t v){return (V)wasm_f32x4_convert_i32x4(wasm_i32x4_extend_low_i16x8(v));}
float lut[65536];
void init(){
 for(unsigned i=0;i<65536;i++){unsigned e=i>>10&31;float f=e?(1+(i&1023)/1024.f)*(1<<e)/32768.f:(i&1023)/16777216.f;lut[i]=(i&32768)?-f:f;}
}
static inline float scale(i8*w){return lut[*(u16*)w];}
void unpackQ(i8 *w,float *out,int n){
 for(int i=0;i<n;i+=32,w+=34){
  float s=scale(w);
  for(int j=0;j<32;j+=8){
   v128_t v=wasm_i16x8_load8x8(w+2+j);
   store(out+i+j,unpack(v)*s);
   store(out+i+j+4,(V)wasm_f32x4_convert_i32x4(wasm_i32x4_extend_high_i16x8(v))*s);
  }
 }
}
void addRow(float*x,i8*w){for(int i=0;i<768;i+=32,w+=34){float s=scale(w);for(int j=0;j<32;j++)x[i+j]+=w[j+2]*s;}}
static inline float dot(const float*x,const float*y,int n){
 V a={0},b={0},c={0},d={0};
 for(int i=0;i<n;i+=16){
 a+=load(x+i)*load(y+i);b+=load(x+i+4)*load(y+i+4);
 c+=load(x+i+8)*load(y+i+8);d+=load(x+i+12)*load(y+i+12);}
 return sum((a+b)+(c+d));
}
static float pack[3072*16],tmp[3072];
static short qx[3072];static float qs[96];
// Use int16 products against one dynamically quantized row during incremental decoding.
void mv(float*x,i8*w,float*y,int k,int n){
 for(int i=0;i<k;i+=32){
  float m=1e-10f;
  for(int j=0;j<32;j++){float a=__builtin_fabsf(x[i+j]);if(a>m)m=a;}
  qs[i/32]=m/16383;float s=16383/m;for(int j=0;j<32;j++)qx[i+j]=(short)__builtin_nearbyintf(x[i+j]*s);
 }
 for(int a=0;a<n;a++){
  V v={0};
  for(int i=0;i<k;i+=32,w+=34){
   v128_t u=wasm_i32x4_dot_i16x8(wasm_i16x8_load8x8(w+2),wasm_v128_load(qx+i));
   for(int j=8;j<32;j+=8)u=wasm_i32x4_add(u,wasm_i32x4_dot_i16x8(wasm_i16x8_load8x8(w+2+j),wasm_v128_load(qx+i+j)));
   v+=(V)wasm_f32x4_convert_i32x4(u)*(scale(w)*qs[i/32]);
  }
  y[a]=sum(v);
 }
}
// Blocked multiplication with transposed, packed tiles. N must be divisible by 8.
void mm(float*x,i8*w,float*y,int m,int k,int n,int fp){
 if(m==1&&!fp){mv(x,w,y,k,n);return;}
 for(int j=0;j<n;j+=8){
  for(int b=0;b<8;b++){
   float*p=(float*)w+(j+b)*k;
   if(!fp){unpackQ(w+(j+b)*(k/32)*34,tmp,k);p=tmp;}
   for(int z=0;z<k;z++)pack[z*8+b]=p[z];
  }
  for(int i=0;i<m;i+=5){
   V a={0},b={0},c={0},d={0},e={0},f={0},g={0},h={0},l={0},q={0};
   float*r=x+i*k;
   for(int z=0;z<k;z++,r++){
    V u=load(pack+8*z),v=load(pack+8*z+4);
    a+=u*r[0];b+=v*r[0];c+=u*r[k];d+=v*r[k];e+=u*r[2*k];f+=v*r[2*k];g+=u*r[3*k];h+=v*r[3*k];l+=u*r[4*k];q+=v*r[4*k];
   }
   float*t=y+i*n+j;
   store(t,a);store(t+4,b);
   if(i+1<m){store(t+n,c);store(t+n+4,d);}
   if(i+2<m){store(t+2*n,e);store(t+2*n+4,f);}
   if(i+3<m){store(t+3*n,g);store(t+3*n+4,h);}
   if(i+4<m){store(t+4*n,l);store(t+4*n+4,q);}
  }
 }
}
void norm(float*x,float*y,float*w,float*b,int m){
 for(int t=0;t<m;t++,x+=768,y+=768){
  V a={0};for(int j=0;j<768;j+=4)a+=load(x+j);float avg=sum(a)/768;
  V v={0};for(int j=0;j<768;j+=4){V s=load(x+j)-avg;v+=s*s;}
  float k=1/__builtin_sqrtf(sum(v)/768+1e-5f);
  for(int j=0;j<768;j+=4)store(y+j,(load(x+j)-avg)*k*load(w+j)+(b?load(b+j):(V){0}));
 }
}
void plus(float*x,float*y,int n){for(int i=0;i<n;i+=4)store(x+i,load(x+i)+load(y+i));}
void gelu(float*x,int n){
 for(int i=0;i<n;i+=4){
 V a=load(x+i);V t=0.79788456f*a*(1+0.044715f*a*a);
 t=(V)wasm_f32x4_min(wasm_f32x4_max((v128_t)t,wasm_f32x4_splat(-5)),wasm_f32x4_splat(5));
 V u=t*t;V s=t*(135135+u*(17325+u*(378+u)))/(135135+u*(62370+u*(3150+u*28)));
 store(x+i,.5f*a*(1+s));
 }
}
void attn(float*qkv,float*y,int m,int past,int causal){
 float p[1024];
 for(int h=0;h<768;h+=64)for(int t=0;t<m;t++){
  int end=causal?past+t+1:m; float *q=qkv+(past+t)*2304+h;
  float hi=-1e30f;
  for(int j=0;j<end;j++){float z=dot(q,qkv+2304*j+768+h,64)*.125f;p[j]=z;if(z>hi)hi=z;}
  float sum=0;
  for(int j=0;j<end;j++){float z=(p[j]-hi)*1.44269504f;
   if(z< -80)z=-80;
   int a=(int)__builtin_floorf(z);float r=(z-a)*.69314718f;
   union{unsigned i;float f;}v;v.i=(a+127)<<23;
   p[j]=v.f*(1+r*(1+r*(.5f+r*(.16666667f+r*(.04166667f+r*.00833333f)))));sum+=p[j];}
  V v[16]={0};for(int j=0;j<end;j++){float*f=qkv+2304*j+1536+h;float s=p[j];for(int a=0;a<16;a++)v[a]+=load(f+4*a)*s;}
  for(int a=0;a<16;a++)store(y+768*t+h+4*a,v[a]*(1/sum));
 }
}
// GitMylo version 0, two PyTorch IFGO layers in checkpoint storage order.
void lstm(float*x,float*w,float*y,float*buf,int m,int layer){
 int k=layer?1024:768;
 float*wi=w+(layer?7340032:0),*wh=wi+4096*k,*b=w+15728640+layer*8192;
 mm(x,(i8*)wi,buf,m,k,4096,1);
 float state[1024]={0},hidden[1024]={0};
 for(int i=0;i<m;i++){
  float*r=buf+4096*i;
  for(int j=0;j<4096;j++)r[j]+=dot(hidden,wh+j*1024,1024)+b[j]+b[4096+j];
  for(int j=0;j<1024;j++){
   state[j]=state[j]/(1+expf(-r[1024+j]))+tanhf(r[2048+j])/(1+expf(-r[j]));
   hidden[j]=y[i*1024+j]=tanhf(state[j])/(1+expf(-r[3072+j]));
  }
 }
}
