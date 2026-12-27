# Third-party notices

Resonance implements the Suno Bark generation and prompt conventions, includes Suno’s v2/en_speaker_6 preset and a decoded Opus preview, and includes metadata from the Bark Speaker Directory. The preview is identified separately from generated takes. Weights and JavaScript dependencies are downloaded from their own repositories on demand.

## Bark and speaker metadata

MIT License

Copyright (c) Suno, Inc

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.


MIT License

Copyright (c) 2023 Roberts Slisans

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

## Model provenance

- [Suno Bark](https://github.com/suno-ai/bark) and its [GGUF conversion](https://huggingface.co/cstr/bark-small-GGUF) carry MIT notices. The conversion bundles the multilingual cased BERT vocabulary. The implementation reads 12 transformer layers per stage, verifies dimensions and uses Q8_0 weights.
- [EnCodec](https://github.com/facebookresearch/encodec) and the [LatentMux export](https://huggingface.co/ai-inspire/latentmux-encodec-onnx) carry MIT notices. See the export’s NOTICE.txt. The 24 kHz encoder and decoder are used at eight codebooks.
- [HuBERT export](https://huggingface.co/Xenova/hubert-base-ls960) and [GitMylo quantizer](https://huggingface.co/GitMylo/bark-voice-cloning) are fetched only for extraction. The [community notebook](https://github.com/serp-ai/bark-with-voice-clone/blob/main/clone_voice.ipynb) and accompanying tokenizer and HuBERT wrapper describe the algorithm. The wrappers carry MIT headers. The checkpoints have their own terms, and redistribution rights have not been assumed.
- [Bark Speaker Directory](https://github.com/rsxdalv/bark-speaker-directory) metadata is attributed in the app. Check permissions for each individual voice, recording or likeness before distributing a result.
- [ONNX Runtime Web](https://github.com/microsoft/onnxruntime) is MIT licensed. [PDF.js](https://github.com/mozilla/pdf.js) is Apache-2.0 licensed. The optional [lamejs](https://github.com/zhuker/lamejs) MP3 encoder is LGPL licensed. These runtime dependencies are loaded separately from versioned CDN URLs.
