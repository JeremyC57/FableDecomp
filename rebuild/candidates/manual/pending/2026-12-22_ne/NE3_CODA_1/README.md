# NE3_CODA_1: eleven CCoda3DSource setters, CCodaObjectList::IsCreated and two C API wrappers take their GameCODA SDK names

15 rows, 13 tracker moves: 9 agree_unverified -> agree_descriptive, 4 split_unknown -> agree_descriptive (14 descriptive lines, 0 placement lines).

**Problem.** The setters were CLibpkObject1D8::SetFloat17C and the like, the wrappers ...OnAcceptingObject; one more row calls them with a made-up class.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3).
- GameCODA SDK 2.10 CODAApi.lib exports every one of these symbols. The eleven setters (Coda3DSource.obj) and IsCreated (ObjectList.obj) are byte-identical to retail
  with no relocations; the neighbours are the SDK members in SDK order. All take descriptive lines (one source).
- 0x00C34050 / 0x00C34180 are Api3DSource.obj's CODA_3DSourceSetMaxDistance / CODA_3DSourceSetConeAngles: their calls go to exactly the setters named here. The
  retail fork tests Is3D once where the SDK build tests it twice, as in the landed CODA_3DSourceSetPosition 0x00C33FD0. They are callers, not list rows.

**Edit.** CCoda3DSource.h and CCodaContext.h get one guarded declaration block each, CodaPositionApi.h two API declarations. The caller 0x00C4EA30 keeps its
own name and model and calls the shared class. The caller 0x00C3D160 (claimed by lane LF2) still binds ?HasEntries@CSlot_00c3cb30@@QAE_NXZ for 0x00C3C980: unchanged. SetParams 0x00C41C40 keeps the inline bodies it already uses (FABLE_RETAIL_SOUND_POSITION_WRAPPERS).

**Pick-any homes.** SetParams 0x00C41C40 (landed) emits copies of ten of the eleven setters from the inline bodies of CCoda3DSource.h. A strong setter
row would have to be linked before it, so these ten rows now see the same inline bodies (FABLE_RETAIL_SOUND_POSITION_WRAPPERS) and emit the setter from a helper
marked as scaffolding. Bytes as at HEAD; every copy in 0x00C41C40 is identical to its home.

**Tests.** Unchanged: they link nothing of the row.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C34050 | descriptive | `_CODA_3DSourceSetMaxDistance@8` | caller, see Names |
| 0x00C34180 | descriptive | `_CODA_3DSourceSetConeAngles@12` | caller, see Names |
| 0x00C3C980 | caller | `?IsCreated@CCodaObjectList@@QBE_NXZ` | GameCODA 2.10 SDK CODAApi.lib exports this symbol; its 23 bytes are identical to the retail row, no relocations |
| 0x00C41440 | descriptive | `?SetMaxDistance@CCoda3DSource@@QAEXM@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C41470 | descriptive | `?SetMinDistance@CCoda3DSource@@QAEXM@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C414A0 | descriptive | `?SetRefDistance@CCoda3DSource@@QAEXM@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C414D0 | descriptive | `?SetRolloff@CCoda3DSource@@QAEXM@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C41500 | descriptive | `?SetDoppler@CCoda3DSource@@QAEXM@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C41530 | descriptive | `?SetConeInner@CCoda3DSource@@QAEXI@Z` | GameCODA 2.10 SDK CODAApi.lib exports this symbol; its 31 bytes are identical to the retail row, no relocations |
| 0x00C41550 | descriptive | `?SetConeOuter@CCoda3DSource@@QAEXI@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C41570 | descriptive | `?SetConeOuterGain@CCoda3DSource@@QAEXM@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C415A0 | descriptive | `?SetDirect@CCoda3DSource@@QAEXH@Z` | GameCODA 2.10 SDK CODAApi.lib exports this symbol; its 31 bytes are identical to the retail row, no relocations |
| 0x00C415C0 | descriptive | `?SetDirectHF@CCoda3DSource@@QAEXH@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C415E0 | descriptive | `?SetMacroFx@CCoda3DSource@@QAEXM@Z` | GameCODA 2.10 SDK CODAApi.lib: symbol with byte-identical body, no relocations |
| 0x00C4EA30 | caller | `?ApplyVoiceBufferProperties@CEAXManager@@QAEJPAUCEAXVoice@@KKPAXK@Z` | caller, see Names |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 15 rows, none new.

**Definers.** Every landed object that defines one of the new names was compiled and compared with its new home (gate step 6b beforehand): one object (0x00C41C40), ten names, all copies identical.

## Landing
- Queue subject: `land: the eleven CCoda3DSource setters, CCodaObjectList::IsCreated and two CODA API wrappers take their GameCODA SDK names, 13 tracker moves (kit NE3_CODA_1)`
- Body: `Each symbol is exported by CODAApi.lib of GameCODA SDK 2.10 with the same body; the caller 0x00C4EA30 now binds the SDK spellings. All fourteen names carry descriptive lines because the SDK is the only source.`
