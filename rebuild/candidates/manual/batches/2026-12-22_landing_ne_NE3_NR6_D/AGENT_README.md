# NE3_NR6_D: the GameCODA rows of the NR6 list take the SDK names

21 rows, 22 tracker moves: 1 agree_descriptive -> -, 1 agree_pdb -> agree_descriptive, 1 agree_unverified -> agree_descriptive, 2 split_unknown -> agree_descriptive, 11 standin -> agree_descriptive, 2 agree_unverified -> agree_std, 1 split_unknown -> agree_std, 1 standin -> agree_std, 2 split_unknown -> agree_unverified (16 descriptive lines, 0 placement lines).

**Problem.** The rows were stand-ins, catalog guesses or an invented class (`CAudioContext`), so class tables, destructors and deleting destructors disagreed on the class.

**Names.** From the reviewed research list NR6 (link_first/agents/NR/NR6), checked again for each row.
- Source: the GameCODA SDK 2.10 libraries. The names are descriptive (one source), because no PDB name set covers this code.
- **CSalOpenAL's class table is complete.** Slot order read from the SDK object itself: `CODA/lib/Win32/CODAApi.lib` (sha256 a1068a241b4447465b21ff7dcefd1b949888baacde4a9b2af091479537abcca9), member `.\Release\SalOpenAL.obj`, relocations of
  `??_7CSalOpenAL@@6B@` (48 bytes): ~CSalOpenAL, Create, Release, SetCaps, Create2DVoice, Create3DVoice, CreateReverb, SetHeadroom, EAXSet, EAXGet, ProcessStart, ProcessEnd. Retail's table 0x012B8C18 has the same 12 slots.
  Slots 1, 2 and 6 were landed under wrong names: 0x00C56A40 (`CAudioContext::Open`), 0x00C56490 (`DestVal_110`) and 0x00C55F00 (`Create_C3DAnimationUtil`). They are in this kit, and both rows that emit the table read 12 of 12 slots OK.
- Create and Release still call their helpers under the landed `CAudioContext` names, and CreateReverb calls the landed `CAudioContextEAX` constructor. Those are CSalOpenAL and CSalOpenALReverb too, but respelling them is a kit of its own.
- **Not proven:** 0x00C5D790 keeps the class CCreatureAction_SummonerFlameSlice, which is wrong for this address (as at HEAD); only its CSalMutex member changes.
- 0x00647AB4 (NPlayerGui::CDrawHealth::Draw) is here for a comment repair only: its `// Flags:` line held prose, which the kit builder read as compiler flags, so every header kit that reached the row stopped. The catalog gives the row no flags, so the `// Flags:` line goes and the prose stays as an ordinary comment. The object is unchanged (SAMEOBJ.tsv).
- 0x00C4D1D1 loses its descriptive line and its binding: it is no function (it lies inside an instruction of 0x00C4D1D0). The clean-up code 0x01216140 jumps to 0x00C53AD0, so its binding of `??1CReverbConstants@@UAE@XZ` moves there, and 0x00C53AD0 takes the name in the same build (owner move: TABLE_CHANGES.tsv deletes the binding at 0x00C4D1D1 and leaves the name with one target). 0x00C53AE0 is the deleting destructor of the class.
- Callers of other lanes that still bind an old name, with the spelling they need:
  0x00CA7A20 `??1?$CGenericList@VCBasePin@@@@QAE@XZ`.

**Edit.** **Headers.** The shared headers get opt-ins that are off by default. All 133 landed rows whose source or test reaches one of them preprocess to the same text as at HEAD (equiv_check.py: 0 differ).

**Funclet rows.** 0x01216230 (0x00C55F00), 0x01216250 and 0x01216258 (0x00C56370), 0x01216318 (0x00C5D790), 0x01217020 (0x00CABE00), 0x012173A0 and 0x012173AB (0x00CB0F10) only include the source of the row in brackets and are in the kit for that reason (INCL.tsv).

**Moves worth a look.** 0x00C5D550 goes from a PDB status to a descriptive one: the PDB name was of the wrong class, so this is a correction and not a loss. The unwind funclets 0x01216250 and 0x01216258 close (agree_std) with their parent 0x00C56370. The copy of `??1CReverbConstants@@UAE@XZ` in the object of 0x00C53AE0 is compared with the new object of 0x00C53AD0 (equal), because the name leaves 0x00C4D1D1 in this kit.

**Tests.** Unchanged unless the kit replaces one; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00647AB4 | caller | `?Draw@CDrawHealth@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z` | comment repair of the `// Flags:` line; no name changes |
| 0x00C33110 | descriptive | `??_VCCodaObjectBase@@SAXPAX@Z` | GameCODA SDK, CODAApi.lib SalPlatform.obj: ??3 and ??_V of CCodaObjectBase are two 5-byte `jmp _CodaFree` bodies; ??3 is the landed 0x00C33100. Called from the clean-up of |
| 0x00C445B0 | descriptive | `?GetEffectiveGain@CCoda2DSource@@UBEMXZ` | descriptive: slot 5 of the CCoda2DSource class table 0x012B7B88; engine/CCodaSource.h declares that slot as `virtual float GetEffectiveGain() const`, and the 3D override 0x00C412D0 multiplies |
| 0x00C53AD0 | descriptive | `??1CReverbConstants@@UAE@XZ` | GameCODA SDK, FloatReverbEngine.obj: the same 7 bytes; stores the class table 0x012B89C4. The clean-up code 0x01216140 jumps here. |
| 0x00C53AE0 | descriptive | `??_GCReverbConstants@@UAEPAXI@Z` | slot 0 of the class table 0x012B89C4; the class is that of the destructor 0x00C53AD0. Compiler-generated: the copy of that unit. |
| 0x00C55F00 | descriptive | `?CreateReverb@CSalOpenAL@@UAEPAVCSalBaseReverb@@XZ` | descriptive, one source (GameCODA SDK 2.10 CODAApi.lib, SalOpenAL.obj ??_7CSalOpenAL@@6B@): slot 6 of the class table 0x012B8C18. |
| 0x00C56370 | descriptive | `??1CSalOpenAL@@UAE@XZ` | GameCODA SDK, SalOpenAL.obj: ??1CSalOpenAL@@UAE@XZ; slots 3..5 and 7..11 of the class table 0x012B8C18 are landed CSalOpenAL methods in the SDK order. HEAD had the descriptive CAudioContext. |
| 0x00C56490 | descriptive | `?Release@CSalOpenAL@@UAEXXZ` | descriptive, one source (GameCODA SDK 2.10 CODAApi.lib, SalOpenAL.obj ??_7CSalOpenAL@@6B@): slot 2 of the class table 0x012B8C18. |
| 0x00C565D0 | descriptive | `??_GCSalOpenAL@@UAEPAXI@Z` | slot 0 of the class table 0x012B8C18; the class is that of the destructor 0x00C56370. Compiler-generated: the copy of that unit. |
| 0x00C56A40 | descriptive | `?Create@CSalOpenAL@@UAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z` | descriptive, one source (GameCODA SDK 2.10 CODAApi.lib, SalOpenAL.obj ??_7CSalOpenAL@@6B@): slot 1 of the class table 0x012B8C18. |
| 0x00C5D550 | descriptive | `??0CSalMutex@@QAE@XZ` | GameCODA SDK, SalMutex.obj: the same two references. It stores the class table 0x012B8FC8, not that of HEAD's class CFireEffectCreationSet, so a PDB status becomes a descriptive one (CALL_TARGETS.tsv). |
| 0x00C5D570 | descriptive | `??1CSalMutex@@UAE@XZ` | GameCODA SDK, SalMutex.obj: ??1CSalMutex@@UAE@XZ is the same 17 bytes; class table 0x012B8FC8. |
| 0x00C5D5B0 | descriptive | `??_GCSalMutex@@UAEPAXI@Z` | slot 0 of the class table 0x012B8FC8; the class is that of the destructor 0x00C5D570. Compiler-generated: the copy of that unit. |
| 0x00C5D790 | caller | `??1CCreatureAction_SummonerFlameSlice@@QAE@XZ` | calls 0x012B8FC8 by name |
| 0x00C6CAC0 | caller | `??1CSalRenderPanDelay@@UAE@XZ` | the destructor stays out of line for the deleting destructor 0x00C6D350 of the same unit, as retail calls it |
| 0x00C6D350 | descriptive | `??_GCSalRenderPanDelay@@UAEPAXI@Z` | slot 0 of the class table 0x012BED7C; the class is that of the destructor 0x00C6CAC0. Compiler-generated: the copy of that unit. |
| 0x00CA4870 | descriptive | `??1CCritSec@@QAE@XZ` | DirectShow base classes, wxutil.h: `~CCritSec() { DeleteCriticalSection(&m_CritSec); }` (inline there, emitted out of line). |
| 0x00CA7A10 | descriptive | `??1?$CGenericList@VCBasePin@@@@QAE@XZ` | DirectShow base classes, amfilter.h: CEnumPins (class table 0x012BF69C) has `CGenericList<CBasePin> m_PinCache` at +0x18; the class template adds nothing to CBaseList, as in the landed |
| 0x00CABE00 | caller | `??0CVsyncCallbackTimer_00cabe00@@QAE@PAUCSource_00cabe00@@PBU0@@Z` | calls 0x00CB12E0, 0x00CB1540 by name |
| 0x00CB0F10 | caller | `??1CMsgThread@@QAE@XZ` | its lock is the shared CCritSec (engine/CBaseVideoRenderer.h); the copy of the destructor it emits takes that name |
| 0x0122AE30 | caller | `?GlobalMethodTailThunk_0122ae30@@YIXXZ` | the exit-time destruction of the static object at 0x0143BDB0 calls 0x00C56370 by name; its own name and the data name stay descriptive |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 21 rows, none new.

**Definers.** The 15 new selves were compared with every landed object that defines one of them (gate step 6b's reading): every copy is identical to its home. 0x00C5D570 emits its destructor from the class's inline body, as pick-any, because 0x00C5ECA0, 0x00C5ED90 and 0x00C6E630 emit the same copy. 0x00C565D0 takes /EHsc from the unit it includes (CATALOG_EDITS.tsv), so its copy of ~CSalOpenAL equals 0x00C56370.

**Names still open at the link.** None: 0x00CB12E0, which 0x00CABE00 calls, took its name with the landed kit NE3_SELF_1.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: the GameCODA rows of the NR6 list take the SDK names, 22 tracker moves (kit NE3_NR6_D)`
- Body: `CSalOpenAL, CSalMutex and base classes, named from the GameCODA SDK 2.10; the CSalOpenAL class table is complete.`
