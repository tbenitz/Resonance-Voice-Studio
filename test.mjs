// Optional development checks. Run with node --test test.mjs on Node 22+.
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
const html=readFileSync(new URL('index.html',import.meta.url),'utf8')
const [shared,worker,ui]=[...html.matchAll(/<script[^>]*>([\s\S]*?)<\/script>/g)].map(m=>m[1])
const api=new Function(shared+';return {readNPZ,npz,OFFICIAL,COMMUNITY,MODELS}')()
const original=Buffer.from(ui.match(/officialData="([^"]+)"/)[1],'base64')
test('application, dedicated worker and model manifest',()=>{
 new Function(shared+ui)
 new Function(shared+worker)
 assert.equal(api.OFFICIAL.length,271)
 assert.equal(api.COMMUNITY.length,15)
 assert.equal(api.MODELS.bark[2],435056512)
 for(const [,url,n,digest] of Object.values(api.MODELS)){
  assert.ok(n>0)
  assert.equal(new URL(url).protocol,'https:')
  assert.match(digest,/^[a-f0-9]{64}$/)
 }
 const bytes=Buffer.from(worker.match(/atob\("([a-zA-Z0-9+/=]+)"\)/)[1],'base64')
 assert.ok(WebAssembly.validate(bytes))
})
test('official Suno v2/en_speaker_6 round-trip and corruption rejection',async()=>{
 const a=await api.readNPZ(original)
 assert.deepEqual([a.s.length,a.c.length,a.f.length],[309,928,3712])
 const data=await api.npz(a).arrayBuffer(),b=await api.readNPZ(data)
 for(const k of ['s','c','f'])assert.deepEqual(a[k],b[k])
 new Uint8Array(data)[209]^=1
 await assert.rejects(api.readNPZ(data))
 b.c[42]=1024
 assert.throws(()=>api.npz(b))
})
test('long text, multilingual segmentation, speakers and chapter assignments',()=>{
 const segment=new Function(ui.slice(ui.indexOf('function splitText'),ui.indexOf('let statTimer'))+';return segment')()
 const options={mode:'Production studio',target:9,chapter:900,sentence:200,dialogue:350,paragraph:450}
 const line='Dr. Smith walked down the road. He looked back.'
 const a=segment((line+'\n').repeat(1200),'n',options)
 assert.equal(a.length,2400)
 assert.equal(a.map(x=>x.text).join(' '),Array(1200).fill(line).join(' '))
 const b=segment('Chapter 1\nAlex: Hello!\nSam: こんにちは。','n',options,{Alex:'a',Sam:'s'},{'Chapter 1':{voice:'v'}})
 assert.deepEqual(b.map(x=>x.voice),['v','a','s'])
 assert.equal(b[0].pause,900)
 assert.equal(b[2].pause,0)
})

