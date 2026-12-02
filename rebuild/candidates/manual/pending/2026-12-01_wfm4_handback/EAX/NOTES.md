# wfm4 EAX: 0x00C604E0 CEAXListener::CEAXListener(EAXVERSION) (owner WM4EAX)

Landing order (round 3, configuration B, coordinator ruling R-WM4EAX-1):
1. `UNITS/EAX` (land_all / land_scripted): unit `00c4e2f0` (the binder 0x00C4E2F0 and its funclet 0x012160C0) and unit `00c52840`.
   Apply its relabel.tsv (00c4e2f0, 00c52840; no 0x00C51A20 line) before any strict stage. Its EXPECTED_MOVES.tsv is the UNITS stage.
2. `NEW/` (0x00C604E0) with verify_and_land, **straight after** step 1. Write the oracle length as **1093**. NEW/EXPECTED_MOVES.tsv is
   the UNITS -> NEW stage. Then the coordinator closes the wfm2 hold of 00c604e0 in HOLDS.tsv (line 322 at 02:46Z; match by content).

## Round 3: the ruling, the verifier's items, and what changed
**Round 2 was wrong about 0x00C52840.** Ruling R-WM4EAX-1 (COORDINATOR_RULING.md, 02:06Z; also in the brief) says it lands in this unit. Round 2
(02:16Z) moved it to a HELD folder and called the ruling "withdrawn". That is reversed: the row is back in UNITS/EAX, RESULTS ACCEPT,
VERDICTS ready, and the HELD folder is kept only as work/superseded/HELD_round2. Nothing in any source or test changed in round 3.
- **Ruling condition 1 (VERDICTS).** 00c52840 ready (R-WM4EAX-1), consistent with RESULTS ACCEPT. All 3 run rows and NEW are ready.
- **Ruling condition 2 (DEBT, and the 0x00C51A20 relabel probe).** DEBT.tsv books:
  - the kept `SetEffectProperty_00c68f90` callee spelling, with its queued respell (NAME_FIXES_QUEUE land1120nf165 `?EAX4FXSlot@CEAXListener@@...`, matched by content);
  - the strict RELOC_IDENTITY cause (0x00C51A20 catalog label `CEAXManager::QueueCommit`);
  - the pre-existing self split against binder 0x00C3DF10 (F-WM4EAX-2);
  - the 3-spelling 0x00C51A20 split.

  The relabel line `00c51a20 CCodaEAX ProcessChanges` was probed once, against a control:
  - With the line, 0x00C52840 grades strict RM PASS (it is RELOC_IDENTITY without it, so the shadow is in use).
  - Landed binder 0x00C51EB0, which binds `?QueueCommit@CEAXManager` there, goes from strict RM PASS to RELOC_IDENTITY.
  - 0x00C51A20's own row gains a STANDIN_LEAF warning.

  The line only moves the identity break onto another landed row, so it is not added (GATES.md table; evidence/relabel_probe_00c51a20).
  F-WM4EAX-1 relabels 0x00C51A20 together with its self and binders. Note also that the `?ProcessChanges@CCodaEAX` spelling this row binds at 0x00C51A20
  is itself the queued land1120nf165 respell of that address, so the row adds no new name there.
- **Ruling condition 3 / verifier fix (EXPECTED_MOVES per stage).** Expectations were written first (EXPECTED_round3_written_at.txt,
  02:39:34Z). Then three sandboxes were measured from the current repo: H; U_B = H + UNITS/EAX; UN_B = U_B + NEW.
  - H -> U_B: 00c4e2f0 split_unknown -> agree_descriptive; 012160c0 standin -> agree_std (RP-1); 00c604e0 standin -> agree_unverified.
  - U_B -> UN_B: 00c604e0 agree_unverified -> agree_descriptive.
  - 00c52840 split_unknown 2 -> 2, 00c51a20 3 -> 3, 00c3c360 20 -> 19. 0 new or wider splits.

  The first measuring pass overlapped the wfr3-C07 landing marker (02:39:46Z). It was re-run after C07 (02:43Z), and again after wfr3-C08
  changed the tables (02:50Z, the pass of record). All three passes read the same moves.
  - The tracker queue moves open 1160 -> 1159 and partial 2903 -> 2904. That is NAME_FIXES_QUEUE line 12018 (land1120nf165,
    0x00C51A20 `?ProcessChanges@CCodaEAX`) going open -> partial, because binder 0x00C52840 now binds the queued spelling.
  - land_check's tracker stage compares status moves only (land_check.py stage_tracker).

  EXPECTED_MOVES_AFTER_NEW.tsv is withdrawn, because the ruling asks for the two per-stage files.
- **Funclet DESCRIPTIVE line (verifier's question).** Kept. The NF498 SDK funclets 0x01216180 / 0x01216360 carry the same kind of line and
  read agree_std at HEAD through RP-1 (checked in the H record). With 0x00C52840 in the run the parent closes, and 012160c0 reads agree_std
  the same way. The line's note was rewritten (it said "needed while the parent stays split").
- **Ruling condition 4 / verifier fix (name_gate per configuration).** Configuration B is the landed one:
  - 0x00C4E2F0: HEAD FAIL (6) -> PASS. That holds at the UNITS stage alone too; there NEW's ctor line reads DEBT, not DESC;
  - 0x00C604E0: repo FAIL (1) -> PASS;
  - 0x00C52840: HEAD FAIL (6) -> FAIL (3), all pre-existing (GATES.md, line by line).

  The round-2 configuration-A claim (FAIL (1) for 0x00C4E2F0) no longer applies, and its DEBT line is dropped: the split closes.
- **Notes.** T3 nf404 line matched by content (line 3043 at 02:46Z). F-WM4EAX-1 now names 0x00C52840 as a binder to respell
  (only its 0x00C68F90 call), not a held port to land.
- **Re-graded at the current HEAD**, after the wfr3-C08 landing (tables 02:43:54; graded 02:49:23-02:50:52Z), with no landing marker.
  A full pass after C07 (02:41:45-02:43:27Z) read the same. The re-grade covered:
  - vland non-strict and strict, HEAD and new, for all 3 run rows, plus the post-NEW strict grade;
  - NEW non-strict, strict, and strict on the unit shadow;
  - leaf and `.drectve` compares; pk 00c52840;
  - the relabel probe;
  - `apply_table --dry` (7 lines) and the configuration-B table;
  - name_gate (B and HEAD);
  - the tracker (3 sandboxes);
  - the staleness check, old-spelling census and T3 grep.
- **Run just before the C07 marker** (02:36Z), on inputs C07 did not change: the 00c52840 test and mutations, and purity.
- **Not re-run** (inputs byte-identical; the verifier re-took them after wfn4-N2): the link census, which already had the 00c52840 object
  in sets A and B, the other rows' mutations, the funclet control, and laymove.

## Blocker, re-checked at HEAD
- The draft (wfm2 P2, unchanged) grades RELOCATION_MATCH PASS non-strict and strict at HEAD, with oracle length 1093.
  - The first grade read DIFFER(1093v1104). The cause was UNMATCHED_ROWS' length estimate, which counts 11 int3 pad bytes. The source was fine.
- name_gate FAIL (1) on the repo tables. Landed binder 0x00C4E2F0 binds the address as `??0CProgress_00c4e2f0@@QAE@J@Z`, a row-local
  stand-in. That is the brief's blocker, still present.

## How the binder was ported (by hand, read against retail)
Retail 0x00C4E2F0, 91 bytes, reads:
- the EH frame;
- `push 4F0h ; call 0x00C3C360` (CodaMalloc direct);
- the block spilled to the EH slot; state 0;
- `je` to a null store;
- `push 1 ; mov ecx,eax ; call 0x00C604E0`;
- `mov [esi+0E4h],eax ; xor eax,eax`.

The funclet at 0x012160C0 pushes the block and calls 0x00C33100, which is `jmp 0x00C3C370` (CodaFree).

C++ constructs that give this shape:
- The direct CodaMalloc call with no thunk is `new` through a class operator new that is an inline forwarder: `CCodaObjectBase::operator new`
  `{ return CodaMalloc(size); }` (engine/CCodaObjectBase.h). The funclet's call to a separate 5-byte `jmp CodaFree` is the same class's
  inline operator delete, emitted out of line for the EH cleanup. That object copy is `??3CCodaObjectBase@@SAXPAX@Z`, 5 bytes, `jmp _CodaFree`.
  pk reads it EQ at 0x00C33100.
- 0x4F0 is sizeof(CEAXListener) in the header. laymove confirms sizeof 1264 on both sides.
- `push 1` is EAXVERSION 1. In engine/EAXNativeTypes.h that is `EAX1`. The SDK 2.10 release object passes 4 (EAX3) and allocates 0x7C4,
  so the native GameCODA build differs from the shipped SDK here. FOLLOWUPS F-WM4EAX-5 covers the enum.
- `[esi+0E4h]` is `CCodaEAX::m_pEAXListener`, and the method returns int 0.

The SDK itself (CODAApi.lib CodaEAX.obj, re-read here) has `?CreateEAXListener@CCodaEAX@@AAEHXZ` with the same body shape:
`new CEAXListener(v)`, then store to the listener member, then return 0.

So the source is three lines on the two headers, with opt-ins `FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS` and
`FABLE_RETAIL_CEAXLISTENER_CREATE_PASS30`, both already in the headers. The first compile was RELOCATION_MATCH, raw-equal to HEAD.
No probe failed, and there was nothing left to tune: every instruction already matched. What changed is only the spellings the bytes
are bound to. The pre-existing `FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR` is not defined in the row (the advisor's minimal-define
point), so the object gains only the two 5-byte operator copies.

## Following the chain to 0x00C52840 (unit 00c52840, lands under ruling R-WM4EAX-1)
0x00C52840 bound 0x00C4E2F0 as `Probe@AudioEnvironment`, and that split was already there. Retail 0x00C52840, 311 bytes, reads:
- `sub esp,74h`;
- 27 dword stores to a stack block, then `rep movsd` (ecx 1Bh) into `this+8`;
- `call 0x00C4E2F0 ; test ; jne`;
- `[esp+0Ch]=0` (the change-list out pointer), `-10000` at `[esp+10h]`;
- `push &out, 4, &value` with `ecx=[ebx+0E4h]` and `push 5, 0`, then `call 0x00C68F90`;
- `push 0, out ; call 0x00C51A20 ; xor eax,eax`.

The stores are, field for field in order, the `CENVIRONMENT` of engine/CodaEnvironment.h: the two pan vectors 0, -1000, -100, 0, 1.49,
0.83, 1.0, -2602, 0.007, 200, 0.011, 7.5, 1, 1, 0.25, 0, 0.25, 0, 5000, 250, 0, -5. So the row is a local `CENVIRONMENT env;` with 27
member stores and `m_EnvState = env;`. The CODAApi.lib `?Create@CCodaEAX@@QAEHXZ` has the same opening (its env is at +0x10 and some
values differ: a later SDK). The tail is `CreateEAXListener()`. On 0, the slot-0 `EAXREVERB_ROOM` (5) set of -10000 through the listener is
followed by `ProcessChanges(lpChanges, 0)`. The first compile was raw-equal to HEAD.

Two names stay at their landed or header spelling on purpose:
- 0x00C68F90 keeps HEAD's landed spelling `SetEffectProperty_00c68f90`. No PDB set has either spelling. It is an `_<addr>` spelling, and
  its SDK respell `?EAX4FXSlot@CEAXListener@@QAEHKKPAXKPAPAU_CHANGES@@@Z` is already queued (NAME_FIXES_QUEUE land1120nf165). Respelling only this
  binder would open a split against the landed self and the binders 0x00C52980 and 0x00C51EB0. Ruling R-WM4EAX-1 lets the row land with the
  spelling kept, DEBT naming the queue line; the cluster port is F-WM4EAX-1.
- 0x00C51A20 takes the header spelling `ProcessChanges@CCodaEAX` in place of the stand-in `Apply@AudioEnvironment`. It stays at 3
  spellings, and its catalog label `CEAXManager::QueueCommit` is the reason for the strict RELOC_IDENTITY on 0x00C52840. HEAD has the same
  RELOC_NAME warning, and HEAD's strict grade is LEAF_MISMATCH. A relabel line for 0x00C51A20 alone was probed in round 3 and rejected
  (it breaks landed 0x00C51EB0's strict grade). The cluster port in F-WM4EAX-1 clears it.

Unit 00c52840 is its own unit in the run (UNITS.tsv), separate from unit 00c4e2f0 and the NEW row. Round 2 had held it; ruling R-WM4EAX-1 lands it (round 3).

## Tests (R-WFM4-1)
- 0x00C4E2F0: the row text is pasted verbatim on the headers (`#define private public` for the private member, the wfm2 pattern).
  Instrumented CodaMalloc / CodaFree and a stub CEAXListener ctor drive the normal and null-allocation paths.
- 0x012160C0: the funclet's own code runs only under /EHsc. The lane compiles tests /Od without /EH: a probe showed that a pasted
  body then never calls CodaFree on a throw. So this test **links the row object** (behaviour_of's `sobj` fallback). It reaches the
  private CreateEAXListener / m_pEAXListener through an explicit template instantiation, which skips access checks. That keeps the
  row's exact `AAE` symbol, which `#define private public` would turn into `QAE`. A throwing stub ctor shows the funclet passes the
  block to CodaFree and the exception propagates.
- 0x00C52840: row pasted, three instrumented callees, order logged. Mutations c1 / c3 / c4 FAIL (evidence/mutations_r3_00c52840.txt).
- 0x00C604E0: the wfm2 test, unchanged, already in the R-WFM4-1 form. Two mutations FAIL.

## Names
- `?CreateEAXListener@CCodaEAX@@AAEHXZ`, `?Create@CCodaEAX@@QAEHXZ`, `??0CEAXListener@@QAE@W4EAXVERSION@@@Z` and
  `?ProcessChanges@CCodaEAX@@AAEXPAU_CHANGES@@PAUEAXSOURCE_tag@@@Z` are defined in both GameCODA SDK libs. WM4EAX re-read them with
  llvm-nm on the SDK tree in the session scratchpad. No PDB set has them, so they get DESCRIPTIVE lines, one-source:gamecoda-sdk. The
  ProcessChanges binding needs no line: name_gate reads it as DEBT at an already-split address.
- `EAX1`, `EAXREVERB_ROOM`, `CENVIRONMENT` field names, `m_EnvState` and `m_pEAXListener` are the header spellings.
- No `Unproven` / `VirtualNN_` / `_<addr>` spelling is introduced. The one `_<addr>` spelling in the unit is the landed callee
  `SetEffectProperty_00c68f90`. HEAD 0x00C52840 binds it too, and its respell is queued. It lands under ruling R-WM4EAX-1, with DEBT (F-WM4EAX-1).

## Advisor review items (closing checks)
- Funclet as a run row: land_scripted treats a row whose unit is another address as a binder and checks only its grade. Simulating
  the lander's `V.obj_text` on the final funclet object reads `?CreateEAXListener@CCodaEAX@@AAEHXZ`. NF404 b5 is the precedent: funclet
  rows in a parent's unit, with RESULTS written in the `(parent)` form, which this run uses too.
- "No worse" for 0x00C52840 strict was measured, not inferred, in round 1 (at the wfr3-C06 HEAD; not re-taken since; evidence/u00c52840_round1/grades).
  HEAD's own text, with only its Leaf line made a full symbol, graded strict RELOC_IDENTITY with two RELOC_NAME warnings (Probe -> 0x00C4E2F0, Apply -> 0x00C51A20).
  Round 3's direct HEAD strict grade, with the short catalog Leaf, is LEAF_MISMATCH. The port grades the same with one
  (ProcessChanges -> 0x00C51A20). Ruling R-WM4EAX-1 lands that unit (round 3).
- Strict after NEW lands: with a `00c604e0 CEAXListener::CEAXListener` catalog line added to the relabel shadow, 0x00C4E2F0 (and its funclet)
  still grade strict RELOCATION_MATCH PASS, and 0x00C52840 grades the same RELOC_IDENTITY as before (round 3, configuration B: UNITS/EAX/evidence/grades/r3_c3pn_st.txt).
