# run slotleaf (agent NFB18, 2026-12-09): 16 SalSw voice slot functions and the buffer's MoveFrom, self respells (PRIORITY nfb6)

16 rows, all ACCEPT: MATCH + test PASS, strict headers + strict leaf and non-strict (runwork grades copied as evidence below).
FABLE_ROOT wt_BEH69 at ba0073c239.

## The cut and its closing proof (R-NFB4-2)
`evidence/CUTS.tsv` row `slotleaf` (root evidence/CUTS.tsv and evidence/REFGRAPH.tsv, built by address):
- Each address has **no code reference** in retail (`tools/refgraph.py`: E8/E9 rel32 and absolute dwords over the whole image). Its only references
  are .rdata entries of the voice vftables 0x012B5C10 / 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 (and the OpenAL voice vftables for
  0x00C59770 / 0x00C597B0). 0x00C5D010 has no reference at all (SDK: no caller either).
- Each address has **no reloc_bindings line** (no witness binds any spelling to it).
- Each body is a **leaf** (no call / jmp out), so the header port spells no callee.
- The landed stand-in vftable emitters (0x00C3F3D0 / 0x00C3F490 / 0x00C59BA0 / 0x00C5B1A0 / 0x00C555E0 / 0x00C55130 ...) emit 1-2-slot models that
  do not name these slots (NFB4 evidence/VT_JOIN.txt), and vftable data slots are not bound.
So every landed caller and every witness of each respelt address is in the run (there are none): the cut is closed under one name.
B rows: none references these addresses (REFGRAPH col 9).

## Self respells (old -> new), names
| address | was | now | slot |
|---|---|---|---|
| 00c3f430 | ?Get@T@@QAE_NXZ | ?IsSoftware@CSalVoice@@UBE_NXZ | 0x012B5C10 #4 |
| 00c3f440 | ?Get@T@@QAE_NXZ | ?Is3D@CSalVoice@@UBE_NXZ | #5 (Base / SwBase / SwVoice / 2D) |
| 00c3f500 | ?Get@T@@QAE_NXZ | ?IsSoftware@CSalSwBaseVoice@@UBE_NXZ | #4 (software tables) |
| 00c3f550 | ?Get@T@@QAEHXZ | ?GetPlatformObjectSize@CSalSwBaseVoice@@MAEIXZ | #19 |
| 00c3f560 | ?Get@T@@QAEHXZ | ?GetPlatformBufferLoopStart@CSalSwBaseVoice@@MAEIXZ | #20 |
| 00c3f570 | ?Get@T@@QAEHXZ | ?GetPlatformBufferEnd@CSalSwBaseVoice@@MAEIXZ | #21 |
| 00c3f580 | ?Hook@T@@QAEXHHH@Z | ?MixReverbInput@CSalSwBaseVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z | #25 (SwBase / SwVoice) |
| 00c3f590 | ?Hook@T@@QAEXHHH@Z | ?MixChannel@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@II@Z | #26 (SwBase / SwVoice) |
| 00c54c00 | ?StoreConstant_00c54c00@CClass_00c54c00@@QAEXJJ@Z | ?StartRunOut@CSalSw3DVoice@@UAEX_J@Z | 0x012B8AE0 #27 |
| 00c551a0 | ?Get@T@@QAE_NXZ | ?Is3D@CSalSw3DVoice@@UBE_NXZ | 0x012B8AE0 #5 |
| 00c551b0 | ?Hook@T@@QAEXHHH@Z | ?MixChannel@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@II@Z | 0x012B8AE0 #26 |
| 00c551c0 | ?Hook@T@@QAEXHHH@Z | ?MixReverbInput@CSalSw3DVoice@@UAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z | 0x012B8AE0 #25 |
| 00c59770 | ?CheckPosition@CCodaVoice@@UAEJ_J@Z | ?Resume@CSalBaseVoice@@UAEI_J@Z | #10 (all) |
| 00c597b0 | ?SetPositionC@CCodaVoice@@UAEX_J@Z | ?ReleaseEnvelopes@CSalBaseVoice@@UAEX_J@Z | #12 (all) |
| 00c5a210 | ?SetPositionB@CSoftwareVoice@@UAE_NKK@Z | ?Stop@CSalSwBaseVoice@@UAE_N_J@Z | #11 (software tables) |
| 00c5d010 | ?CopyFrom@CAudioRingBuffer@@QAEXPBV1@K@Z | ?MoveFrom@CSalSwBuffer@@QAEXAAV1@I@Z | - |

All 16 are GameCODA SDK 2.10 spellings (one source; no PDB set has any): DESCRIPTIVE_NAMES.tsv (one-source:gamecoda-sdk; 0x00C59770 / 0x00C5D010
REPLACE their style lines by address). Proof per row: `tools/sdkcmp.py` (SDK release COMDAT v retail): 12 byte-identical, 0x00C3F570 / 0x00C54C00
identical with the member offset 8 higher (native CSalBaseVoice adds m_pEAXSource), 0x00C3F580 / 0x00C3F590 pure in the SDK CSalSwBaseVoice (the SDK
SalPlatform.obj ??_7CSalSwBaseVoice slots 33/34 are __purecall, overridden by CSalSw2DVoice::MixReverbInput / MixChannel), empty in the native fork.
Slot positions: root evidence/VTABLE_<addr>.tsv. Several of the old selves (?Get@T@@QAE_NXZ, ?Hook@T@@QAEXHHH@Z) are one made-up spelling on several
addresses; the run takes 9 addresses off them.

## Headers (HEADERS/, add-only; ppid HEADERS/logs/ppid.txt = evidence/PPID_includers.txt)
- engine/CSalSw3DVoice.h: `FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES` (inside PASS23): the six SDK overrides of 0x012B8AE0 (Is3D, Mix, MixReverbInput,
  MixChannel, StartRunOut public; InitParams protected), H-NFB4-2. Overrides only: the slot order is unchanged.
- engine/CSalSwBuffer.h: `FABLE_RETAIL_CSALSWBUFFER_MOVEFROM`: `void MoveFrom(CSalSwBuffer &,unsigned int );` (public, SDK spelling).
- vftable probe (evidence/PROBE_2D3D.txt): ??_7CSalSw3DVoice with the macro on has 28 slots, overrides at 5 / 22 / 24-27 (retail 0x012B8AE0 has 28).
- ppid: 47 landed includers same, 0 differ; positive control: the 5 rows that define a new macro differ, the other 11 same.
  hdrcheck2: default and every pre-existing macro `same`.
- Not in this run: engine/CSalVoice.h's R-NFB4-1 slot-order opt-in (no row here emits a vftable; it is on the stage overlay).

## Gates
- Grades: runwork grades (head ns/st, new ns/st): new 16/16 MATCH PASS strict and non-strict. STANDIN_LEAF warnings on 0x00C59770 / 0x00C597B0 /
  0x00C5A210 / 0x00C5D010 (catalog name of the old stand-in) are cleared by relabel.tsv.
- relsym 16 objects, 0 problems (evidence/GATES.txt); pk_all: each object defines only its leaf, plus for 0x00C597B0 the pick-any NOADDR inline
  COMDAT of the header's IsReleasingEnvelopes (HEAD's object carried its own inline getter the same way); no NEQ.
- symeq: no ??_G / ??_E gained (evidence/SYMEQ.txt).
- purity: genuine/genuine x16 (evidence/PURITY.txt).
- tracker (evidence/TRACKER_MOVES.txt): 14 moves (12 standin -> agree_descriptive, 0x00C597B0 / 0x00C5A210 agree_unverified -> agree_descriptive);
  EXPECTED_MOVES.tsv.
- land_check pre: stops at the claim stage (the coordinator's); lcrest: PASS (holds, results, stale).
- orig/ = the main checkout's current files (cmp, 32 files); the three headers equal the main checkout's.
- TABLE_CHANGES / HAND_TABLE_CHANGES / T3_PULL / CATALOG_CHANGES: header only (no reloc_bindings line deleted or respelt; no T3 line names a row;
  CompilerFlags unchanged).

## Tests
New production-linked tests (each `// Pass: <addr>_TEST PASS`, replacing the catalog patterns PASS_<addr> of the gapscan rows): raw storage at the
header layout, qualified non-virtual calls; protected members through a never-constructed test-only derived accessor. They check the result and that
no other byte of the object changes; Resume / ReleaseEnvelopes / Stop / MoveFrom check their state transitions.

## Held from this cut (root HELD.tsv)
0x00C3F450 (slot 6, IsCreated) and 0x00C3F460 (slot 3, SetBuffer): closed alone too, but their retail bodies differ from the SDK's
(`xor al,al` v the SDK flag test; `m_pcBuffer=0; return 0` v `return 0`), so the name rests on the slot position alone (R-NFB4-1).
