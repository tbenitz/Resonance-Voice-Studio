# Resonance Voice Studio

A single-file Chrome app for local Suno Bark Small speech generation and voice experiments. This is an experimental build. Start with a short sentence and an official voice, then check each take before committing to a long production.

[Open index.html on GitHub](https://github.com/tbenitz/Resonance-Voice-Studio/blob/main/index.html) and use **Download raw file**. Open the saved HTML in Chrome. No install, API key, build step or inference server is needed. For static hosting, select **Settings → Pages → Deploy from a branch → main → /(root)** and save. The app itself only needs the HTML file.

## First session

1. Select **English 01** or **English 06**. Pressing the speaker avatar plays a reference. The initial waveform and player contain a preview decoded from Suno’s v2/en_speaker_6 preset. They are labelled as a preview.
2. Type a sentence and press **Generate speech** or Ctrl + Enter. The first speech run downloads about 506 MB. **Models** lets you prefetch, retry, release memory or clear cached weights. The header shows the provider used during inference.
3. Try **Diagnostics → Run speech benchmark**. It uses English 01, seed 77 and “The rain has finally stopped.” The reported elapsed time includes any necessary downloads. The test takes can be opened in **Library & History**.
4. To assign voices, put each speaker on a separate line such as `Alex: I can hear you.` and use the people icon in the editor. Chapter headings can start with `#` or `Chapter`. Check assignments before generating.
5. Open **Projects → Timeline** for individual edits, takes, locking, chapter selection or export. Completed segments save individually. Pause waits for the current segment. Stop discards pending queue entries, leaving projects and saved takes available. Reopen the project and use **Generate missing**. After a crash or reload, check **Queue**.
6. Use **Storage & backup** regularly. Browser storage belongs to the current browser profile and origin. A downloaded copy and a hosted copy can have different libraries. Model caches can be rebuilt. Personal recordings and voices need backups. An exported backup is unencrypted.

## Models and processing

| Component | Pinned artifact | Approximate size | Local execution |
| --- | --- | ---: | --- |
| Bark Small | [Q8_0 GGUF](https://huggingface.co/cstr/bark-small-GGUF/tree/04321dc14108ac2f0d8ecc1e222dc364fc3f0e96) | 435.1 MB | Custom WGSL or WASM SIMD |
| EnCodec decoder | [24k/decoder_fp32.onnx](https://huggingface.co/ai-inspire/latentmux-encodec-onnx/tree/a14cc36ba3547f29cb35bb413b602af6a8949882/24k) | 46.6 MB | ONNX Runtime Web / WASM |
| ONNX Runtime Web | [1.23.2](https://cdn.jsdelivr.net/npm/onnxruntime-web@1.23.2/dist/) | 23.9 MB | Cached JS and WASM |
| HuBERT Base LS960 | [Quantized graph](https://huggingface.co/Xenova/hubert-base-ls960/tree/26a36c4d330d0b28be1d453e3eee92fd8dd10aac/onnx) | 95.6 MB | WASM, only for extraction |
| Bark semantic quantizer | [GitMylo checkpoint 14](https://huggingface.co/GitMylo/bark-voice-cloning/tree/c26e70f3311c6973ca86511dd18b6a8ee073e830) | 104.0 MB | WASM SIMD, only for extraction |
| EnCodec encoder | [24k/encoder_fp32.onnx](https://huggingface.co/ai-inspire/latentmux-encodec-onnx/tree/a14cc36ba3547f29cb35bb413b602af6a8949882/24k) | 63.0 MB | WASM, only for extraction |

All required artifacts, sizes, hashes, voice IDs and community metadata are embedded in the HTML. Network requests retrieve public model files, optional libraries, voice presets and previews. There is no application endpoint for uploading scripts, microphones or generated audio. A network connection is required for uncached dependencies. For offline use, keep a downloaded copy and cache the models and voices from that copy first. A fresh, offline visit to a hosted URL depends on the browser’s page cache.

The official Suno repositories inspected contained PyTorch weights. The proposed Xenova Bark endpoints returned HTTP 401 in this environment, and the inspected Transformers.js registry lacked a suitable Bark implementation. The app uses the quantized conversion of Suno’s three Small transformers. It reads the embedded BERT vocabulary and validates model architecture and tensor dimensions. This avoids relying on a speculative Bark ONNX interface.

The generator merges text and semantic history, samples semantic tokens with end-of-sequence detection, generates two interleaved acoustic streams and fills six more codebooks using the noncausal fine model. The decoder consumes eight active books at 75 frames per second and emits mono 24 kHz audio. The default speed option uses 480 history tokens and 240 new acoustic tokens per window. Long-form mode or turning off the extended window restores 630 and 60. A repetition guard can retry up to twice with recorded seed changes.

**Auto** prefers a hardware WebGPU adapter. **WebGPU preferred** also allows software adapters. Both fall back to WASM when GPU setup or execution fails. **WASM** is CPU-only. The balanced profile keeps one expanded GPU stage at a time. The performance profile can retain all three. The transformer worker reserves about 608 MiB of WASM working memory plus runtime overhead. GPU stage buffers, downloads and browser copies add substantial transient memory. The low-memory profile releases the inference worker between segments. The 8 GB Chromebook target has not been hardware-certified.

### Presets and extraction

- The voice manifest comes from the [Suno tree](https://github.com/suno-ai/bark/tree/f4f32d4cd480dfec1c245d258174bc9bde3c2148/bark/assets/prompts) and the [community directory](https://github.com/rsxdalv/bark-speaker-directory/tree/a9cbf7fe4a01e486dbe278c2c7f475e1ccb32b1b/public/voices). Community sample and preset paths resolve against the individual voice folder. The directory’s [Suzue contribution](https://github.com/rsxdalv/bark-speaker-directory/pull/2) illustrates the format.
- Design Studio can start without history or branch from a saved voice. The sparkle action on a completed take saves the actual semantic, coarse and fine arrays. A description is a listening note. It does not control physical traits.
- Clone only an authorized recording. Use an isolated 5–12 second sample. Reference extraction follows the [community notebook](https://github.com/serp-ai/bark-with-voice-clone/blob/main/clone_voice.ipynb) with a windowed-sinc 16 kHz resampler, HuBERT encoder layer 9, the trained two-layer IFGO LSTM, a 10,000-way projection and eight 24 kHz EnCodec books. The browser redirects the pinned ONNX graph’s output and reads fixed checkpoint tensor ranges. It never executes Python pickle code. An updated checkpoint requires revalidation. The graph and quantizer interfaces are specific to the pinned revisions.
- The NPZ inspector reads stored or deflated ZIP entries, including int32, int64, big-endian and Fortran-order NPY arrays. Exports are little-endian int32. Validation includes CRC, shape, vocabulary, frame ratio and agreement between the coarse rows and the first two fine rows.
- Delete retained raw references in **Voice Cloning → References**. A saved clone also stores the selected preview. Delete the voice to remove that preview. Use NPZ alone to transfer only the prompt. Disclose generated audio and respect the speaker’s rights.

## Test report

Tests used Chromium in an isolated Linux environment, with locally served copies of the downloaded model binaries. Pinned public URLs were checked separately for file length, initial bytes and cross-origin headers. No inference was sent to an external service.

| Check | Result |
| --- | --- |
| Real WASM inference | English 06 produced 3.16 s for “Hello.” An independent local transcription heard “uh, hello.” English 01 produced 4.60 s for “The rain has finally stopped.” The local transcription matched that sentence. |
| Sequential production | Two English 01 segments completed in the same worker. After reload both takes were present. Joined WAV decoded to 169,040 samples, or 7.043 s, including a 550 ms pause. SRT boundaries were 0–4.600 s and 5.150–7.043 s. |
| Speed | That run took 246.9 s and 224.8 s per segment on the test CPU with other tests running. These figures include initialization and contention. They are unsuitable as Chromebook or GPU benchmarks. |
| WebGPU | All shader variants compiled on Chromium’s software adapter. A three-position semantic forward pass and a cached continuation differed from WASM by at most 0.00644 and 0.00383 in absolute logits. End-to-end physical GPU performance, driver loss and hardware memory limits remain unverified. |
| NPZ | Suno English 06 and community Suzue loaded. Browser export of Suzue matched all three source arrays exactly with NumPy. A changed ZIP payload was rejected. The original Python Bark runtime was not run. |
| Reference extraction | A test fixture decoded from the bundled Suno preset yielded 307 semantic tokens and 462 frames with eight books. Against an independent Python ONNX/NumPy calculation on that fixture, 89.9% of semantic IDs and 100% of acoustic IDs agreed. Semantic IDs varied between the two environments. |
| Synthetic voice | With no reference, seed 77 and a text temperature of 0.62, Bark generated 4.36 s of speech. Using that take’s saved tokens as history with seed 222, it read a different sentence in 2.24 s. Local transcription recovered “The rain has finally stopped” and “What a lovely morning” respectively. Speaker similarity was not scored. |
| Cloned voice reuse | Reusing an extracted prompt produced waveform audio, but a local transcription differed substantially from the target. Some unconditioned or custom prompts produced repeated symbols, noise or incorrect speech. A bounded retry now catches long single-token stalls. Speaker similarity and transcription fidelity are unverified. |
| Storage and editing | Restored a voice, a five-region draft and a 147,840-sample recording from a local backup. Tested project reopen, speaker assignment, timeline insert, move and lock, selection tools, effects, and playback during navigation. |
| Formats | Imported example Markdown, DOCX, EPUB, SRT and text PDF files. Produced WAV, MP3, SRT and VTT output. The MP3 check verified nonempty encoder output. Scans need external OCR. |
| Layout | Opened the standalone file, inspected Chromebook-sized and phone layouts, and traversed all five workspaces and the guide. |
| Long input | Automated splitting covered 2,400 sentences. Actual generation and assembly were tested with two consecutive segments. Five-minute, half-hour and multi-hour renders, every voice, physical microphone capture and interrupted GPU execution have not been exhaustively tested. |

### Current limits

This build uses Bark Small Q8_0 only. It does not expose a full-size model or other Bark weight precisions. Voice cloning and synthetic candidate reuse are experimental. No calibrated speaker similarity, automatic voice-drift classifier, independent formant-preserving pitch shift, word-level transcript alignment, live spectrogram, overlapping mix bus, or OCR is included. Boundary processing uses silence trimming, edge fades and measured pauses. Playback streams one region at a time and can have small scheduling gaps. For long exports use Chrome’s save-file picker or chapter exports. A single RIFF WAV must fit its 4 GB size field. A crash can lose the active segment, and an individual model download restarts if cancelled.

### Development checks

Run `node --test test.mjs` with a recent Node release to check the embedded module, model manifest, official preset round-trip, corrupt input rejection, speaker assignment and segmentation. The source for the SIMD module is [kernels.c](kernels.c). The app runs directly from the HTML. For source inspection, the module was built using Zig 0.13 with the following commands.

```sh
zig cc --target=wasm32-freestanding -msimd128 -O3 -ffast-math -fno-builtin-expf -fno-builtin-tanhf -nostdlib -c kernels.c -o kernel.o
zig wasm-ld --no-entry --export-all --allow-undefined --strip-all -z stack-size=131072 kernel.o -o kernels.wasm
```

See [third-party notices](NOTICES.md) for source and license information.
