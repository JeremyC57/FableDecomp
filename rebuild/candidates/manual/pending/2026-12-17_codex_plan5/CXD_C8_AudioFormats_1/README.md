# CXD_C8_AudioFormats_1

Base: 56a0fbad14988c3d2750b8f6ebd30d756e13ab03

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 22 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c2d920 (g31). The prior unit lacked a descriptive record at 00c2d800. Check its evidence and the complete caller set together.
- 00c2d9a0 (g31). The prior unit lacked a descriptive record at 00c2d890. Check its evidence and the complete caller set together.

## Original review

## Scope

These 24 decisions cover 21 split_unknown and three standin addresses in the sample format, virtual player, segment reader and RIFF input paths. The pending check passed against 323 ledger lines and the reservation check returned RESERVED_OK. No files, vtable guards or header ownership are requested.

## Playback

The 14h-byte CAudioFormat in libpk/CAudioFormat.h stores length and loop bounds at +0, +4 and +8, channel count and codec at +0ch and +0eh, and sample rate at +10h. The physical player tests EAX after HasLoop and obtains the first boundary at 00c27375. The virtual player uses the same format at sample +8 for GetBytesPerSecond at 00c351ca, GetLoopStart at 00c351d4 and GetLoopEnd at 00c351e0. Its +4h float is the byte rate, consistent with the calculation at 00c2d840. The separate duration method at 00c2d9a0 calls BytesToSeconds with the sample length.

The start calls at 00c208bf, 00c20989 and 00c20b2e use the virtual player at event +78h. The 28h-byte receiver, CSample format and the position pair match libpk/CVirtualPlayer.h and libpk/CCustomDriver.h. Start reads the loop count and fraction, computes the intro, loop and tail spans and initializes the current phase. Its parameter types follow the shared Start declaration over the local long handle and SEventLevel views.

The neighboring bank event predicate follows the AddEvent call's bool result in AL at 00c2e907. The character test is a four-byte prefix comparison five characters from the end. It does not validate the last character as a digit.

## Readers

The file wrapper at 00c2da10 jumps directly to 00c3aa40. In libpk/CSegmentFile.h the first member of CSegmentFile is a CBufferedRangeReader, which in turn begins with a PKCBufferedReader. The range fields at +70h, +74h and +78h belong to the middle layer. The proposal keeps the outer nonconst GetPosition and places the const implementation on that middle layer. The reader's destructor and size query forward to the first member at 00c4b270 and 00c4aa30. The existing PKCQueues hold on the former's own EH aliases remains unchanged.

The measured StreamReader table at 012b4f9c contains 00c34710, 00c426c0, 00c426e0 and 00c42720. The CPKRiffReader prefix at 012b4fac contains 00c34790, 00c42850, 00c426e0 and 00c42720. The stack object at 00c347d5 takes the latter table, calls Open, and restores the former table at 00c347ee before closing on either path. Base slot 0 inlines the table write and Close. Derived slot 0 calls 00c34780 which performs the same base teardown. The proposal names this shared body for the base table it writes.

## Application boundary

The playback callers overlap DriverGroups and CodaApi. The chunk reader at 00c347b0 is already in CodaApi. Base input method 00c426c0 belongs to lane C, seek 00c426f0 to the B pilot and deleting wrapper 00c34790 is parked under the shared D4 scope. Keep their bindings coordinated before applying the table names. The RIFF slot 1 and common slot 2 decisions record existing retail entries. No virtual declarations are staged.

## Additional address references

- 00c2d800  `?BytesToSamples@CAudioFormat@@QAEKK@Z`  
  one-source:libpk/CAudioFormat.h and 00c34630 ADPCM decode. The decoder calls this before expanding the compressed sound. The input byte count is divided by block alignment then multiplied by samples per block. The PCM sizing path at 00c2d920 shares the conversion.
- 00c2d820  `?SamplesToBytes@CAudioFormat@@QAEKK@Z`  
  one-source:libpk/CAudioFormat.h and 00c2d920 PCM sizing. The reverse operation divides samples by samples per block and multiplies by block alignment. The caller constructs a PCM format with the same channels before this call.
- 00c2d890  `?BytesToSeconds@CAudioFormat@@QAEMK@Z`  
  one-source:00c2d9a3 duration and libpk/CAudioFormat.h. The caller pushes the format length. The target converts whole blocks to samples and divides by the sample rate, returning a float.
- 00c2d8e0  `?HasLoop@CAudioFormat@@QAEJXZ`  
  one-source:00c2736a physical playback and libpk/CAudioFormat.h. Both loop bounds at +4 and +8 are tested. The function writes all of EAX with zero or one, and playback tests EAX before fetching the loop start. Keep the caller's long result.
- 00c2d900  `?GetLoopStart@CAudioFormat@@QBEKXZ`  
  one-source:00c27375 and 00c351d4 playback calls. The two players pass the format pointer, and the target reads the unsigned word at +4. Both caller declarations are const. This is the first loop boundary.
- 00c2d910  `?GetLoopEnd@CAudioFormat@@QBEKXZ`  
  one-source:00c271f0 and 00c351e0 playback calls. The same two callers declare this const. The target returns the end at +8 or the full sample length at +0. The virtual player subtracts the first boundary to determine loop length.
- 00c2d920  `?GetPCMBufferSize@CAudioFormat@@QAEKXZ`  
  one-source:libpk/CAudioFormat.h and CDriver at 00c1e280. CalculateNumBytesToHold16BitData calls this on its sample format. The method converts the length to samples and back using 16-bit PCM, then returns the larger byte count.
- 00c2ecd0  `?IsSubEventName@@YI_NABVCString@@@Z`  
  one-source:00c2e8d0 CBankProcessor::AddEvent. The bank processor calls the helper at 00c2e902 and tests AL at 00c2e907. With sub-events enabled it skips names whose last five characters start with _SUB. Keep the caller's fastcall bool and CString reference.
- 00c351b0  `?Start@CVirtualPlayer@@QAEXPAUCSample@@PAUSSamplePlaybackPosition@@M@Z`  
  one-source:libpk/CVirtualPlayer.h and 00c20880 playback. The event passes its embedded player at +78h, sample, playback position and pitch. The target reads CAudioFormat at sample +8, applies Fraction and LoopsRemaining and fills the three phase lengths, tick and playback rate in the 28h-byte player.
- 00c3a9c0  `?Reset@CBufferedRangeReader@@QAEXXZ`  
  one-source:libpk/CSegmentFile.h and 00c3aa50 SetRange. The reader clears RangeStart, RangeLength and ReadOffset at +70h through +78h. Read uses this reset on a failed block transfer.
- 00c3a9d0  `??1CBufferedRangeReader@@QAE@XZ`  
  one-source:libpk/CSegmentFile.h and 00c2dbe0 file destruction. The segment destructor calls this on its first member. The jump reaches 00c4b270 for destruction of the contained PKCBufferedReader at offset zero.
- 00c3a9e0  `?Read@CBufferedRangeReader@@QAEJPAXJ@Z`  
  one-source:libpk/CSegmentFile.h and 00c2da20 segment parsing. Keep the signed count declaration used by the file constructor. The implementation clamps to remaining bytes, reads through 00c4b890 and advances the offset. On failure it resets the range and returns -1.
- 00c3aa30  `?GetCount@CBufferedRangeReader@@QBEKXZ`  
  one-source:libpk/CSegmentFile.h and 00c2da20 segment parsing. The constructor queries the reader's count. The jump to 00c4aa30 uses its first member PKCBufferedReader without adjusting ECX. The header declares this getter const.
- 00c427d0  `?FindChunk@CPKRiffReader@@QAE_NPAUSRiffChunk@@_N@Z`  
  one-source:00c42850 RIFF and WAVE checks. The derived Open calls this at 00c428d7 and 00c42943. It can rewind to offset 12, scans eight-byte chunk headers and skips odd sizes with padding. On a match it records the size and data offset.
