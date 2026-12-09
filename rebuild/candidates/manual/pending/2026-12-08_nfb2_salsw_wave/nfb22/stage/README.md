# NFB22 stage (cumulative overlay of the SalSw wave, PRIORITY nfb6) -- resume point (NFB21's, updated by NFB22 2026-12-09)

NFB22 update (2026-12-09), base main 77221f97a0:
- **Step 03 sub-run 2a (run flipa) is LANDED** (453be0d537): 0x00C5AF50 / 0x00C5B480 read CSalSwBaseVoice::m_ProcessBuffer / m_FormatBuffer.
- **Step 03 sub-run 2b (run flipb) is handed back (on main when last checked)**: 0x00C5A2A0 InitPlay@CSalSwBaseVoice, 0x00C5A5B0 ConvertFormat@CSalSwBaseVoice,
  0x00C59860 InitPlay@CSalBaseVoice, binder port 0x00C5C290.
- **Runs srcv and cur are handed back (on main when last checked)**: 0x00C5B030 ConvertSampleRate (+ caller 0x00C5B480); 0x00C5A250 SetPlayCursor, 0x00C3F510
  GetPlayCursor (slots 14 / 13).
- **The ctor 0x00C5B1A0 is HELD** (root HELD.tsv): its closure is the whole of steps 04-06 (see below). The stand-in statics g_mixRing /
  g_monoRing / g_mixRingData / g_monoRingData stay witnessed by it; D-NFB20-2 and 0x0143C5C0 / 0x0143CBC0 go with it.
- The overlay stage/HEADERS is unchanged: main + the R-NFB4-1 CSalVoice.h opt-in FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER (still used by no run;
  the ctor probe x/probe_ctor used it).
- The B regrade at 77221f97a0 is DONE and clean (NOTES.md, evidence/B_regrade/); redo it after the ctor unit.

## What the ctor unit needs (the next agent's first target; x/refgraph.tsv and x/cuts.tsv are regenerated at 17df27b49b)
- **Vftable slots of ??_7CSalSwBaseVoice@@6B@ still without a landed SDK self** (probe: evidence/CTOR_00c5b1a0_vftable_slot_symbols.txt), with the
  row that holds each slot today:
  - Release 0x00C5A1F0 (binder 0x00C3F490), PlayQueue 0x00C5B250, StartRunOut 0x00C5A6B0, Mix 0x00C5B0F0: each closes alone or with one binder.
  - SetPlayBuffer@CSalSwBaseVoice 0x00C5A2E0 (a Create user: it needs the 0x00C5CE00 cut) and InitParams 0x00C5BD00 (refgraph: slot 22).
  - Create@CSalSwBaseVoice (row not identified here), Update (B's 0x00C5B7C0: read its self from B's batch, never respell it), the dtor
    0x00C3F490 (refgraph: the 0x012B5C60 emitter) and ??_E 0x00C3F5A0 (refgraph: slot 0).
  - 10 CSalSwBaseVoice symbols are still without a landed self after flipb / cur, and 22 at the CSalBaseVoice / CSalVoice level.
  - The CSalBaseVoice level: PlayBuffer 0x00C59720, EAXGet 0x00C59820, Create / Release, ??_E 0x00C3F470; the CSalVoice level defaults.
- **Callees of the ctor to respell, each with its own callers:** 0x00C59BA0 ??0CSalBaseVoice (other caller 0x00C72600), 0x00C5CE00
  ?Create@CSalSwBuffer@@QAEXPAXIIIII@Z (callers 0x00C556E0, 0x00C5A2E0, 0x00C5C290), 0x00C6B9A0 ??0CSalSwFilter, 0x00C5D0A0 (drop the
  ??0CAudioRingBuffer line, witness 0x00C3F760).
- **Callers of the ctor (binder ports):** 0x00C3F600, 0x00C3F760, 0x00C555E0.
- **Header opt-ins (add-only, ppid each):** default ctors in CSalSwBaseVoice.h and CSalBaseVoice.h (H-NFB2-1), Create (and Validate /
  SetSize for 0x00C5CEB0 / 0x00C5CE60) in CSalSwBuffer.h, a CSalSwFilter ctor, the private static arrays m_asProcessBuffer / m_asFormatBuffer
  (`0PAFA`, short).
- **Small cuts that close alone today (cuts.tsv), in a sensible order:** {0x00C5CEB0 Validate, 0x00C5A250}, {0x00C5CE60 SetSize, 0x00C5A3C0},
  0x00C5B0F0 Mix, 0x00C5B250 PlayQueue, 0x00C5A6B0 StartRunOut, 0x00C59720 PlayBuffer, 0x00C59820 EAXGet, {0x00C5A1F0 Release, 0x00C3F490}.
  0x00C5C290 -> ?InitPlay@CSalSw2DVoice@@MAEXXZ waits on the Create cut and the 2D proof of 0x012B5D70 (F-NFB22-2).

## Lessons (NFB22)
- CSalSwBuffer.h's inline accessors (GetWriteBuffer, GetReadBuffer, GetBuffer, GetNumObjects, GetNumValid, GetObjectSize, GetReadPos with
  FABLE_RETAIL_CSALSWBUFFER_CURSOR_PORT30) reproduce retail's load order; no layout view of the buffer was needed in six ports.
- A stand-in callee the unit does not respell is called through a row-local view class and a cast (0x00C5CEB0, 0x00C3C4A0), so the bound
  spelling does not move.
- When a row stops emitting a stand-in that another unported row still emits, the line is re-witnessed in HAND_TABLE_CHANGES (out-of-run witness).
- Build x/<run>_descriptive_names_after.tsv (tools/dnafter.py) before trkrun3.

---
(NFB21's text follows, unchanged.)

# NFB21 stage (cumulative overlay of the SalSw wave, PRIORITY nfb6) -- resume point (copied from NFB20's, updated by NFB21 2026-12-09)

NFB21 update (2026-12-09): the optional 0x00C3C840 respell is LANDED (run c840 = NF432 hold_d1 rebuilt on main: ??_GCVtable_012b5868 ->
??_GCCodaObjectBase@@UAEPAXI@Z; batches/2026-12-09_landing_nfb21_c840). It released T3 nf404's 0x00C3C840 identity lines and nf432's held row.
Step 03 sub-run 1 (run stat: the four static-storage rows as the SDK definitions, R-NFB2-2) is handed back land-ready; sub-run 2 (the forced flips) is NOT started; see '## NFB21 step-03 survey' at the end. The overlay stage/HEADERS = main + the R-NFB4-1 CSalVoice.h opt-in
(CSalSw3DVoice.h / CSalSwBuffer.h == main at the end of NFB21).


NFB20 update: run e4c0 is LANDED (batches/2026-12-09_landing_nfb20_e4c0): 0x00C3E4C0 -> ??1CSalSwBuffer@@UAE@XZ + binder ports 0x00C5D0C0 / 0x0122AE40 / 0x0122AE50,
the 4 unwinds regraded unchanged (ICF rule; their parents' member classes are step-03 debt D-NFB20-2). Table add ??1CSalSwBuffer@@UAE@XZ 00c3e4c0 00c5d0c0.
(NFB20) Not started then: the optional 0x00C3C840 respell (NFB21: LANDED), step 03 onward. Base for the next run: main HEAD after e4c0 lands (wt_BEH69 was d8ec75b989).


FABLE_ROOT = wt_BEH69 at cbf7f3fdea (main HEAD is now 998c92eac3 with all five NFB19 runs landed; base the next runs on it, see runs/rmbuf/README.md for the method) (has slotleaf / slotleafb). Overlay `stage/HEADERS/`: only engine/CSalVoice.h differs from $W
(R-NFB4-1 opt-in FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER, ppid-proven by NFB18; no run uses it yet). CSalSw3DVoice.h / CSalSwBuffer.h in it equal $W.
x/refgraph.tsv regenerated at cbf7f3fdea: only the 16 slotleaf selves changed v NFB18's; every code ref / witness column is identical, so NFB18's CUTS hold.

| step | rows | state |
|---|---|---|
| slot36 | 0x00C3F450 IsCreated, 0x00C3F460 SetBuffer | LANDED (in main at 998c92eac3) |
| bufdef (B) | 4 CSalSwBuffer definers + 8 binder ports | LANDED (in main at 998c92eac3) |
| queue (Q) | 3 queue/source definers + 3 binder ports; opt-in FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER | LANDED (nfb19c) |
| setplay (S) | 0x00C59880 SetPlayBuffer + binder 0x00C5A2E0 (using-declaration view for the protected call) | LANDED (HEAD 4c87f8351c) |
| rmbuf | 0x00C44270 RemoveBuffer (R-NFB19-1) + Advance 0x00C44320 re-port; opt-in FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER | LANDED (HEAD 998c92eac3; main also deleted the stale ?Release@CItem@@QAEXXZ 00c3c5f0 00c44270 line) |
| R-NFB4-4 0x00C3E4C0 | LANDED (NFB20 run e4c0). Was: probe: retail's 7 bytes need the NF404 opt-in FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR; the SDK has the dtor as a pick-any COMDAT in SalPlatform / SalSw3DVoice / SalSwBaseVoice.obj | R-NFB19-2 ACCEPTED (closes R-NFB2-3); run not started, plan below |
| 03 statics + forced flips + ctor | as NFB18's table (nfb18/stage/README.md); the atexit thunks 0x0122AE40 / 0x0122AE50 jump to 0x00C3E4C0, so they wait on R-NFB19-2 (the rest of step 03 can be staged meanwhile: R-NFB2-3 allows staged ??1CSalSwBuffer bindings); the static respells (0x0143BF68 g_mixRing / 0x0143BF88 g_monoRing -> the SDK statics, R-NFB2-2) touch every bufdef binder again (they cast those statics) | not started |
| B regrade (read-only) | 0x00C5B7C0, 0x00C724F0 at HEAD 998c92eac3 | DONE: RELOCATION_MATCH / MATCH PASS strict + non-strict, with and without the stage overlay; only the accepted GetDesc alias warning (evidence/B_regrade/) |
| 04 / 05 / 06, 0x00C5ACB0, g_OpenAL, slot 19 | NFB2's order | not started |
| 0x00C3C840 respell | ??_GCCodaObjectBase (NF432 hold_d1) | LANDED (NFB21 run c840) |
| 03 sub-run 1 (stat) | 0x01224BE0 _$E1 / 0x0122AE40 _$E2 / 0x01224C00 _$E4 / 0x0122AE50 _$E5 = `CSalSwBuffer CSalSwBaseVoice::m_FormatBuffer; ... m_ProcessBuffer;` | handed back land-ready (NFB21 runs/stat); binds B's m_ProcessBuffer reference |
| 03 sub-run 2 (flips) | 0x00C5AF50 / 0x00C5B480 (binder ports: g_mixRing / g_monoRing -> the members), then 0x00C5A2A0 / 0x00C5A5B0 / 0x00C5B1A0 + funclets (D-NFB20-2) + 0x0143C5C0 / 0x0143CBC0 | not started |

## Resume notes
- Tools: $A/tools (mkrun.sh, grade_run2.sh, gates.sh, bindiff.sh, trkrun3.sh <label> <runs...> (stacking), wit.sh, after2.sh <run> [prior runs],
  ppid.sh (MACRO=...), lcall.sh, purity.sh, passchk.py <run dir>). x/refgraph.tsv is the closure oracle (code refs + witnesses at cbf7f3fdea).
- Binder-port lessons: an inline forwarder in a row-local helper class is emitted as a COMDAT by VC7.1 (made-up symbol); use a using-declaration
  view for protected base calls. Stand-in statics / classes the unit does not respell stay (casts), so their mangled names do not move.
- 0x00C3C5F0: the stale CItem binding is deleted (F-NFB19-1 resolved); its CReferenceLease / CSoundBuffer spellings remain, outside the wave.

## Next: run e4c0 (R-NFB19-2, coordinator 2026-12-09), base origin/FullDecomp HEAD (998c92eac3 or later)
- **Self.** 0x00C3E4C0 becomes `??1CSalSwBuffer@@UAE@XZ`.
  - Row: `#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR`, `#include "engine/CSalSwBuffer.h"`, `CSalSwBuffer::~CSalSwBuffer() {}`. Probe source:
    x/probe_e4c0/00c3e4c0.cpp. It needs no new header shape.
  - Descriptive line, basis `one-source:gamecoda-sdk (inline pick-any dtor)`. It REPLACES any line for 00c3e4c0.
  - The COMDATs ??1 / ??_G / ??_7 CCodaObjectBase are accepted as pick-any symeq copies. Book them as T3 debt (as the NF404 rows do); they
    must stay EQ in pk_all.
- **Binders.** 7 referencers spell the new self (ICF rule: one self, with binders). There are no reloc_bindings lines on 0x00C3E4C0 at
  998c92eac3, so add the witness lines the derive asks for.
  - 0x00C5D0C0 (`?VecDel@T@@`, calls `T::Dtor_00c3e4c0`). It is really ??_GCSalSwBuffer, but keep its self in this run.
  - 0x0122AE40 / 0x0122AE50: atexit thunks on g_AutoTinyThunkObject_0143bf88 / _0143bf68 (`Invoke_00c3e4c0`). Port the call through a cast to
    CSalSwBuffer. The statics' respell is step 03.
  - Funclets 0x01215208 / 0x01216168 / 0x012161F8 / 0x012162F8 have no code of their own: they `#include` their parents 0x00C3F490 / 0x00C55130 /
    0x00C555E0 / 0x00C5B1A0. Those parents' member dtors (stand-in CAudioRingBuffer etc.) are what emit the call. Porting them means the
    member at +0xB4 / +0x1F0 becomes engine/CSalSwBuffer.h's class, or a cast.
  - That overlaps step 03's ctor/dtor rows, so do e4c0 together with step 03's ctors, or first with minimal member-dtor ports.
- **Optional follow-up.** Respell 0x00C3C840 `??_GCVtable_012b5868@@UAEPAXI@Z` to `??_GCCodaObjectBase@@UAEPAXI@Z` (SDK one-source, descriptive
  line) in a small run of its own. Its bytes equal the probe's ??_GCCodaObjectBase.

## NFB20 notes for the next agent
- Step 03 now also owns the e4c0 unwind debt (D-NFB20-2): when 0x00C3F490 / 0x00C55130 / 0x00C555E0 / 0x00C5B1A0 get engine/CSalSwBuffer.h members, their funclets
  01215208 / 01216168 / 012161F8 / 012162F8 start emitting ??1CSalSwBuffer@@UAE@XZ (an inline-dtor opt-in in CSalSwBuffer.h is needed for the dtor parents, whose
  bodies inline the 7-byte store, while the funclet jumps to the out-of-line copy); the ctor parents need ??0CSalSwBuffer@@QAE@XZ for 0x00C5D0C0's neighbour
  0x00C5D0A0 (bindings ??0CStatic_00c5d0a0 <- 01224be0, ??0CAudioRingBuffer <- 00c3f760: a split name).
- The statics 0x0143BF88 / 0x0143BF68 have 3 spellings each plus the thunks' unbound g_AutoTinyThunkObject_* (F-NFB20-3).
- 0x00C3C840: placeholder ??_GCVtable_012b5868 = ??_GCCodaObjectBase@@UAEPAXI@Z (symeq EQ, runs/e4c0/evidence/SYMEQ.txt); T3 nf404 / nf432 (R-NF432-1) name it,
  so its run needs a T3_PULL; its users 00c5eca0 / 00c3f490 / 00c3e2a0 emit their own stand-in ??_G COMDATs.

## NFB21 step-03 survey (read-only, main after nfb21_c840)
- **Static bindings now.**
  - 0x0143BF68: `?g_mixRing@@3VCAudioRingBuffer@@A` (witness 00c5af50) and `?g_CStatic_00c5d0a0_0143bf68@@3UCStatic_00c5d0a0@@A` (01224c00).
  - 0x0143BF88: `?g_monoRing@@3VCAudioRingBuffer@@A` (00c5a5b0) and `?g_CStatic_00c5d0a0_0143bf88@@3UCStatic_00c5d0a0@@A` (01224be0).
  - 0x0143C5C0 `?g_mixRingData@@3PAEA` and 0x0143CBC0 `?g_monoRingData@@3PAEA` (both 00c5b1a0).
  - The thunks 0x0122AE40 / 0x0122AE50 add the unbound g_AutoTinyThunkObject_* (F-NFB20-3).
- **Account B.** 0x00C5B7C0 (B's batch 2026-12-08_landing_acctB_b12a2_c5b7c0) already references the target spelling
  ?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A unbound (F-NFB4-2). It is the fixed point: after step 03 that symbol must be EQ at
  0x0143BF68 with B's row untouched. 0x00C724F0 is also B's. 0x00C5AF50 / 0x00C5B480 appear in that batch only as already-applied NAME_FIXES.
  None of the other step-03 cut addresses is in UNMATCHED_ROWS.tsv or a batches/*acctB* dir.
- **The self spellings to check first:**
  - 0x00C5B1A0 (CSoftwareVoice ctor, row CSoftwareVoice_CSoftwareVoice_00c5b1a0.cpp) has NO self_symbols line.
  - 01224c00 / 01224be0 are `_$E1` (dynamic initialisers).
  - 0122ae40 / 0122ae50 are ?GlobalMethodTailThunk_*.
- **Before building:**
  - Take the static spellings from B's 0x00C5B7C0 HEAD object (nm) + R-NFB2-2, not from memory.
  - Check the access letter: `0` = private static. If so, every referencing row must be a CSalSwBaseVoice member, which forces the
    0x00C5A2A0 / 0x00C5A5B0 flips and their binders.
  - Then probe one static definer with the opt-in before cutting the full unit (NFB18 CUTS.tsv min(0143bf68) / min(0143bf88) /
    min(0143c5c0) / min(0143cbc0) / min(00c5a2a0) / min(00c5a5b0) / min(00c5b1a0)).
