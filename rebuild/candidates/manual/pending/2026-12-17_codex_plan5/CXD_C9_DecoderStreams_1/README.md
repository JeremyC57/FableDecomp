# CXD_C9_DecoderStreams_1

Base: a6d4a82a37ead882c0609208f757a4dccf205ee0. Fourteen decisions only, one deferred identity. The pending check passed 14 proposals against 178 ledger entries. All 31 prospective owners and includers were free in reserved.py. No staging, shared-header claim or verified movement.

## Stream classes

The factory branch at 00c73af0 and libpk/IAudioStream.h establish all three concrete types. The native six-slot tables below come directly from the retail image, in order of the virtual declarations. These addresses are evidence only for any slot outside this unit.

| Type | Table | Deleting destructor | GetLength | Seek | Read | GetRate | GetState |
|---|---|---|---|---|---|---|---|
| IAudioStream | 012beffc | 00c73e70 | 00bfea08 | 00bfea08 | 00bfea08 | 00bfea08 | 00bfea08 |
| CTestToneAudioStream | 012bf014 | 00c73f80 | 00c73eb0 | 00c73ec0 | 00c73f10 | 00c73ed0 | 00c73ee0 |
| COggVorbisStream | 012bf1c4 | 00c88870 | 00c88620 | 00c88640 | 00c886b0 | 00c88740 | 00c88770 |
| CNullAudioStream | 012bf1dc | 00c88900 | 00c888a0 | 00c888b0 | 00c888c0 | 00c888d0 | 00c888e0 |

## Application boundary

Changing the abstract table requires coordinated treatment of the shared T vptr stores and the Ogg destructor. The three matching stores and their unresolved ownership are recorded in LEFT.tsv and the SharedT group. The deleting destructor route is closed in pipeline5. Apply the factory bindings with the constructor names and regrade the six 01216762–0121679f unwind slices. Apply DestroyDecompressor with its caller 00c62750 in DecoderRequests. This caller tests its stream pointer before release and clears it afterwards.

The three Vorbis API decisions retain the native C fastcall names defined in the landed translation units. The two reads of stream information bind through 00c88740 and 00c88780. The latter also binds the opening operation. The two teardown references bind through 00c8c9a0 and 00c885c0. These callers overlap the Ogg constructor and base table work. The three references alone would yield fewer than five moves.

## Individual decisions

| Address | Symbol | Evidence |
|---|---|---|
| 00c73d90 | `?DestroyDecompressor@@YIXPAVIAudioStream@@@Z` | 00c62750 releases the stream at +4 through this helper. It reports a null decompressor from CDecompressorInterface.cpp or deletes through slot 0. The paired factory returns IAudioStream*. |
| 00c73e70 | `??_GIAudioStream@@UAEPAXI@Z` | The scalar deleting destructor occupies slot 0 of the abstract stream table. It restores 012beffc, tests bit 0 of flags and conditionally frees the object. |
| 00c73eb0 | `?GetLength@CTestToneAudioStream@@UAEJXZ` | Slot 1 returns one hour of frames from the sample rate at +0x0c. The matching constructor stores 44100 there. |
| 00c73ec0 | `?Seek@CTestToneAudioStream@@UAEJK_N@Z` | Slot 2 is the seek operation. Its two stack arguments and long result match the interface. It ignores the seek request for the generated tone. |
| 00c73ef0 | `??0CTestToneAudioStream@@QAE@M@Z` | The forced-tone branch constructs this 16-byte object with a float frequency. The constructor installs 012bf014 and sets the position and 44100 Hz sample rate. |
| 00c73f10 | `?Read@CTestToneAudioStream@@UAEJPAUSAudioBuffer@@K@Z` | Slot 3 synthesizes the requested frame count into SAudioBuffer and updates the position from +8. The shared declaration specifies unsigned long frames. |
| 00c88780 | `??0COggVorbisStream@@QAE@PAXABUPKCBufferedReaderParams@@@Z` | The Ogg branch passes its source and reader parameters to this constructor. It initializes the buffered reader, opens the Vorbis state at +0x80 and queries the stream information. |
| 00c888f0 | `??0CNullAudioStream@@QAE@PAXABUPKCBufferedReaderParams@@@Z` | The factory allocates a four-byte object and passes the same two arguments as for the Ogg stream. The only field is the pointer to 012bf1dc. |
| 00c8a7e0 | `@ov_clear@4` | Keep the C fastcall home and 00c8c9a0 binder. The Ogg destructor at 00c885c0 invokes the teardown only when the file is open. |
| 00c8bab0 | `@ov_info@8` | Keep the C fastcall home and 00c88740 binder. 00c88780 requests the current or an indexed link from the same OggVorbis_File. |
| 00c8cae0 | `@ov_open_callbacks@16` | The four-argument libpk fork uses a buffered reader in place of callbacks. The landed vorbisfile.c body invokes _ov_open1 and _ov_open2. 00c88780 calls it under the shorter ov_open alias. |
| 012beffc | `??_7IAudioStream@@6B@` | Six slots comprise the base deleting destructor at 00c73e70 followed by five pure calls at 00bfea08. The Ogg destructor at 00c885c0 already emits the IAudioStream spelling. |
| 012bf014 | `??_7CTestToneAudioStream@@6B@` | 00c73ef0 installs this six-slot stream table in the generated tone branch. The operations start at 00c73eb0, 00c73ec0 and 00c73f10. |
| 012bf1dc | `??_7CNullAudioStream@@6B@` | 00c888f0 installs this six-slot table. Its deleting destructor is 00c88900, followed by five null stream operations at 00c888a0 through 00c888e0. |
