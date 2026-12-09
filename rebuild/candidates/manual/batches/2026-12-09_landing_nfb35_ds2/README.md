# Landing nfb35_ds2 (2026-12-09, account A, agent NFB35): DS output cut 2 of 3

Three buffer-creation rows on engine/CSalOutputDs.h (the header landed with ds1; ds2's copy is byte-identical, checked at landing). Bytes
unchanged: RELOCATION_MATCH PASS non-strict and strict at HEAD, new and after.
- 0x00C57140 `CDSoundStreamBuffer::CreateBuffer` -> `CSalOutputDs::CreateDSBuffer` (SDK member name, one source; retail signature: 3 params,
  unsigned channel count from `cmp edi,2 ; ja` at 0x00C571EA).
- 0x00C57380 `CDSoundStreamBuffer::CreateAndPlay` -> `CSalOutputDs::CreateBuffer` (slot-position: slot 3 of vftable 0x012B8DF8).
- 0x00C56D70 `CDSoundStreamBuffer::CreateLoopingBuffer` -> `CSalOutputDsReverb::CreateReverbBuffer` (style: retail-only slot 4, the slot
  name B's engine/CSalOutputKS.h declares).
- Table: 1 delete, 1 add. descriptive_names: the three lines replaced by address. No tracker move (all three stay agree_descriptive).
- RN-NFB35-2 (coordinator): ds1's two `one-source:sdk` data lines stay as landed. Making 0x012AC6D4 / 0x012AC644 match their agree_std
  siblings is a later tidy-up, not worth a re-landing.
- Flag F-NFB35-2: 0x00C57140 still binds the landed `??0CWaveFormatExtensible@@QAE@KGG@Z` (0x00C56EC0) through a row-local struct; the SDK
  spells the class CSalWaveFormatExtensible. Out of this cut.
