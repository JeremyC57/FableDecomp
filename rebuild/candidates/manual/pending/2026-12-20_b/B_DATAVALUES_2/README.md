# B_DATAVALUES_2: 21 landed functions get retail's constants, and their globals' first values come from the data object

Account B link-first kit (B4; sheets DATA_VALUES_2, FIND_POINTER_PAIR and row 0x009A25D0 of DATA_VALUES_1, list of account A). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_DATAVALUES_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at de45c0957f9 plus the new header as one throwaway commit of the builder's own clone. Gated at eb2d94976f.

**Problem.** Some rows load a constant that differs from retail's; RELOCATION_MATCH never compared the value. Others define a global of the game themselves, without retail's first value.

**Wrong constants.**

| Row | Retail | Was | Is | Test edited |
|---|---|---|---|---|
| 0x009A25D0 CStreamingFontBank::Render | 009a2c12 [01230A5C] float 0.01 | `1/64` | `0.01f` | yes |
| | 009a2dda [0129AB28] float 1/1024 | `1/256` | `1/1024` | yes |
| | 009a2de8 [0129AB2C] float 1/512 | `1/256` | `1/512` | yes |
| 0x006D7E10 CTCHeroExperience::GetExperienceMultiplierFallbackIndex | 006d7e1f [01237F00] double 1.0 | `+ 0.5` | `+ 1.0` | yes |
| 0x00C90D40, 0x00C9DD40, 0x00C9EF70 todB | [012BF260] float 443f115b | `764.6161886f` | `764.27118f` | yes |
| 0x00C90D60, 0x00C9DD60, 0x00C9E280, 0x00C9EF90 | carry a copy of todB in their object | `764.6161886f` | `764.27118f` | the first two |

The value of todB is also the one of libvorbis 1.0.1 lib/scales.h.
The copy of todB in 0x00C90D60 had another shape than its home 0x00C90D40 (a union on the stack, 44 bytes against 29). It now has the text of the home and is identical to it; the function itself is unchanged.

**One constant becomes two (0x009A25D0).** HEAD loads the same wrong 1/256 at two places, retail loads 1/1024 and 1/512. LEAFEQ.tsv names both relocations by their offset (sixth column: 0x80C and 0x81A).
This is the first kit that uses that column; `logs/step7d.txt` holds the output of the gate's step 7d.

**Globals that a row no longer defines.** No other landed row defines them, so the generated data object of the link supplies them with retail's first value.

| Row | Variable | First value in retail | Edit |
|---|---|---|---|
| 0x00828360, 0x00827E40 | g_RegionSearchID 0x013847BC | 1 | both definitions become `extern` |
| 0x0088FC00 | CTCAIScratchpad::TradingPriceMult 0x013833D4 | 1.0f | definition removed, engine/CTCAIScratchpad.h declares it |
| 0x0099E260 | gApplicationLanguage 0x0138E060 | 0x0409 | `extern`, as in engine/ErrorDialog.h |
| 0x00AEAA00 | NParticleEngine::OneOverTickRate 0x01399508 | 1/15 | `extern`; was named g_maxDrawDistance |
| 0x00AEA9F0 | NParticleEngine::TickRate 0x01399504 | 15 | was named g_value_01399504; already `extern` |
| 0x00C33400 | g_SalCaps 0x0139C988 | 160 bytes | the row's own block goes; engine/CodaCaps.h |

The two NParticleEngine names are data symbols of Ego_d.pdb (one PDB).

**Names.**
- 0x00C33400 is CODA_GetCaps: GameCODA SDK 2.10 CODAApi.lib has `_CODA_GetCaps@4` with the same 23 bytes and its relocation on g_SalCaps. One source, no PDB name.
- 0x00C36150 is CSemaphore::Wait, not a string comparison. Retail calls through 0x0143FEAC, the import slot of WaitForSingleObject, and returns 1 when the result is 0x102 (WAIT_TIMEOUT). The object is the member at +4 that 0x00C2A230 builds with the landed CSemaphore constructor 0x00C36120. The method name is descriptive (libpk has no PDB).
- 0x006BCC10 and 0x00A7D050 are STLport's `std::__find` for `const long*` and for `const CANavQuadTreeNode**`, spelt as landed callers bind them (0x006BBFA0 and 0x007CA800; 0x00A780B0). 0x006D7E10 and 0x00A76A80 call them instead of a copy of their own.

**New header.** libpk/CSemaphore.h, needed by 0x00C36150 and by its caller 0x00C2A2A0. The class is as in the landed rows 0x00C36120 and 0x00C36170, which are not edited. The destructor 0x00C36140 is landed under a stand-in class name that libpk/PKCThread.h uses; both stay as they are.

**Not part of this kit.** 0x00C1C030, 0x00C1C0B0, 0x00C1C1A0 and 0x00C1C700 call 0x00C33400 by a made-up name (GetDefaultSettings); rows 0x00C43910, 0x00C449C0, 0x00C418C0, 0x00C448A0 and 0x00C4D340 have other names for 0x0139C988. Neither is new. The 14 rows of the sheet whose edit changes text only are left out.

**Link order.** On the list of open names: 0x006BCC10, 0x00827E40, 0x00A7D050, 0x00C2A2A0, 0x00C33400, 0x00C36150. The others are here because of their values.

**Homes that change from strong to pick-any.**
Homes: 0x006BCC10, 0x00A7D050.

**Proof.** `logs/leafeq.txt`: every leaf equals its HEAD object apart from the names and constants in LEAFEQ.tsv. The gate's step 4c compares the constants with retail: 0 BAD VALUE.

**Tests.** `logs/kit_tests.log`. The test of 0x00C36150 is new: it links the row and uses a real semaphore (a free count returns 0, an empty one 1 after the timeout, WAIT_FAILED 0). The test of 0x00AEAA00 defines the variable itself, because the row no longer does. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_DATAVALUES_2, 21 landed functions get retail's constants, names and first values of globals
- Body: 21 rows. Font quads, an experience multiplier and the Vorbis decibel conversion use retail's numbers; five game globals keep retail's first value; CODA_GetCaps and CSemaphore::Wait get their names.
