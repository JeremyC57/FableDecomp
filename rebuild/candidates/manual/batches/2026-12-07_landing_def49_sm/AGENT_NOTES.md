# Agent DEF49 (2026-12-07): the def lane after DEF48 (worktree wt_DEF49)

## Status
Four runs are ready in `runs/`, in land_scripted format. They hold 21 rows, and every run passes stock land_check pre up to the claim line,
then lcrest.

| run | rows | what |
|---|---|---|
| sm | 3 | **R48-2 solved.** 0x00454629 ctor, 0x00454647 `??_GCSpecialEffectsDef@@UAEPAXI@Z` (respell) and 0x0045C8C3 `?Transfer@CSpecialEffectsDef@@UAEXAAVCPersistContext@@@Z` (respell), on the shared headers. Deletes the last map() binder and two other made-up binders. Retires T3 nf303 (keyed 0x00454629). 4 tracker moves |
| apa / apb / apc | 11 / 4 / 3 | **R48-3 batch A.** 18 CActionParam emitters gain the inline-dtor opt-ins, so their derived `??_G` copies are retail's body. No binding, 0 moves. Split three ways only for land_check's 400 KB screen of head/payload.json |

Shared evidence of apa / apb / apc: `ap_evidence/` (README + evidence/). FLAGS F49-5: sm's `?g_vtbl@@3HB` delete leaves six other
landed row-local rows referencing that made-up spelling with no table line (they need a re-witness or a port).

## Landing order
1. **sm** (independent):
   - pull T3 (`runs/sm/T3_PULL.tsv`, the exact nf303 line);
   - apply the header overlay `runs/sm/HEADERS/engine/{CSubDefClassBase.h, CSpecialEffectsDef.h}`;
   - apply TABLE_CHANGES (3 deletes) and relabel (1 line);
   - land.
2. **apa** (carries `HEADERS/engine/NUISystem_CActionParam{ULONG,State}.h`), then **apb** and **apc**. No tables, no T3, no relabel, 0 moves.

Net moves (`runs/EXPECTED_MOVES_ALL.tsv`; `trkrun.sh all sm apa apb apc`, `runs/TRACKER_all_runs.txt`): exactly 4, all from sm.
- 0x004518E1 split_unknown → agree_std.
- 0x004533C5 split_fixable → agree_pdb.
- 0x00454647 and 0x0045C8C3 rtti_identified → agree_pdb.

Combined witness (all four runs): 81 of 81 table lines reproduced over 21 rows (`runs/WITNESS_control_all_runs.txt`).

## Scope 1: R48-2, the CSpecialEffectsDef ??_G (runs/sm)
- **Model of the difference.** Retail's 0x00454647 is /Os with the implicit `~CSpecialEffectsDef` expanded. DEF48's header port called it
  out of line. Both PDBs give the dtor attributes of the whole chain (type dumps in `$S/w23/agentBEH/pdbq/`, Ego_r TPI 0xB319 and
  FableWin 0xCA72):
  - `~CSpecialEffectsDef`, `~CSpecialEffectsStringMap` and **`~CSubDefClassBase`** are `compiler-generated`;
  - `~CDefClassBase` and `~CDefPointeeBase` are user-declared.
- The shared header declared `virtual ~CSubDefClassBase() { }`. That one extra user-declared inline level is what makes VC7.1 /Os keep
  the derived dtor out of line.
- With `FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR` (a new add-only opt-in in engine/CSubDefClassBase.h, static assert pinned at 27),
  the first compile gave retail's 44 bytes instruction for instruction (vtgate2 slot 0 EQ 44).
- This is a base-header edit because no per-class route can change whether the base dtor is declared. The precedent is
  `FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR`.
- Q49-1 asks whether the implicit form should become the default. The PDBs say yes for every CSubDefClassBase includer, but that
  changes 4,224 includers' preprocessed text and needs its own census.
- **Pragma placement matters.** `#pragma optimize("s", on)` must follow the includes.
  - Before them, the header's inline `~CDefPointeeBase` is defined under /Os, and `??_GCDefPointeeBase` (retail /O2, 0x0042D9A0) reads NEQ.
  - The implicit dtors are defined at first use (the emitter, after the pragma), so the CSpecialEffectsDef `??_G` gets /Os.
  - **Recipe:** a compiler-generated function takes the optimize state at the point its dtor is defined, not where the class is defined.
- **Two emitter rows.** 0x00454647 is a standalone header emitter (the landed 0x0046EF6B form), not an Option S `#include` of the ctor row.
  - Everything the two TUs share is a COMDAT (implicit ctor and dtor), so they link side by side (R52-1: 0 LNK2005 with 21 HEAD
    objects, both orders).
  - This avoids including a ctor row that changes in the same run.
- 0x0045C8C3: declaring an explicit specialization `template <> void CPersistContext::Transfer<CSpecialEffectsStringMap>(...)` without
  defining it gives VC7.1 an ICE (C1001, P2 main.c 148). Calling the header's member template (declaration only) emits the external
  reference.
- **Open: Q49-2.** The witness derive asks for `??$Transfer@VCSpecialEffectsStringMap@@@CPersistContext@@..@Z → 0045c8d3`
  (witness 0045c8c3). That binds 0x0045C8D3's descriptive (style) self, so it is not handed back as a table line. relsym's one problem is
  that symbol.

## Scope 2: R48-3, the CActionParam family (runs apa/apb/apc; held/ap)
- **Census** (`held/ap/CENSUS_raw_def49.txt`): the 253 landed sources naming CActionParam, compiled with catalog flags. 70 objects define
  152 copies of the four `??_G`.
- **Copies grouped by normalized body** (`held/ap/CLASSES_bodies.txt`, address-free mnemonics + relocation names), then by object
  (`held/ap/CENSUS_CLASSIFIED.tsv`):
  - **EQ** (3 objects): only retail-form base copies.
  - **A** (26 objects, /Os): the derived copies call `??1CActionParam{SLONG,ULONG,State}` out of line.
    - Fix: the inline-dtor opt-ins (SLONG landed PASS27; ULONG / State from DEF48's drafts).
    - 22 keep their own function byte-identical, with every copy EQ under the simulated binding.
    - 18 of those are strict-clean and witness-clean: runs apa/apb/apc.
    - Held: 3 rows not strict-clean at HEAD, and 0x00570332, whose table line fails at HEAD (F49-3).
    - Held: 4 rows whose own function changes (`held/ap/PROBE_A.txt`).
  - **B** (20 objects): file-wide `optimize("y", off)` gives the frame-pointer bodies. Port each row with y-off scoped to its own function
    (DEF48's recipe) plus the opt-ins. Not attempted (context).
  - **C** (17 objects, /O2, 25 copies): the /O2 body (`add esp,4`, or the base dtor out of line). These are retail's own discarded
    pick-any copies, and an /O2 row's own copy has no /Os form. Binding the spellings makes them newly NEQ whatever is ported, so it
    needs Q49-3.
  - **C-pragma** (4 objects, 8 copies: 0x00577AC0, 0x005A6CA1, 0x00627BE0, 0x00628000): /O2-shaped copies in rows that carry
    `optimize("s", on)`. By the sm finding, the cause is probably pragma placement relative to the header. Untested.
- The four PDB spellings (DEF48): `??_GCActionParam@NUISystem@@` / `??_GCActionParamState@NUISystem@@` (Ego_d carved, one PDB) and
  `??_GCActionParamULONG@NUISystem@@` / `??_GCActionParamSLONG@NUISystem@@` (FableWin, one PDB).
- The landed 0x0041C88F self and its binder `??_7CActionParam@@6B@` (no NUISystem scope; the right spelling is bound by 005334a0) wait
  with the binding.

## Header-set check
- **Changed (all add-only):**
  - engine/CSubDefClassBase.h and engine/CSpecialEffectsDef.h (DEF set);
  - engine/NUISystem_CActionParamULONG.h and engine/NUISystem_CActionParamState.h (the scope-2 NUISystem headers).
- None is in BRIEF_BEH56's set. BEH56 lists stlport/, fable_algorithm.h, CTCInventoryStats.h and CSpecialEffectsDef.h as the def lane's.
- hdrcheck2: default=same and every pre-existing macro =same on all four.
- Includer preprocess compare: 4,224 (sm) and 31 (ap) landed includers, all same.

## Gates run
Per run (READMEs):
- strict grades;
- relsym (sm: 1, the Q49-2 symbol; ap: HEAD's 4, none new) and ppcheck;
- pk_all vs HEAD, plus `--addrs` simulation;
- vtgate2 / stock vtmi (sm: GATE2 OK on the after tables; ap: 16 / 18 OK, from 0 / 18 at HEAD, F49-2);
- hdrcheck2 and the includer compare;
- the R41-1 census (sm 133 sources; ap: no binding change);
- R52-1 links both orders;
- tracker (trkrun) and the witness stage (F49-1);
- stock land_check pre and lcrest.

## Process disclosures
- **git:** none. The no-op shim is on PATH only inside trkrun.sh (naming_status). land_check ran without it.
- **Writes:** only under `$A`.
- **Landing marker:** polled at start by cq.sh, cl1.sh, grade_run2, gates.sh, lnk.sh, wit.sh, lcall.sh (before pre and before lcrest) and
  census2 (per row). The hdrcheck2 calls, the ap vtgate2 loop, the link-object compile (census2keepall, per row) and approbe.py were
  gated once at their start only. **Not gated:** sm's vtgate2 / vtmi calls, the PK_ADDRS_SIM pk_all loops, trkrun.sh (tracker) and the
  objdump / relsym / ppcheck / preprocess reads.
- **Processes:** no pkill, no kill. One early `cl1.sh` call with relative paths let cl run to its own 300 s timeout (no orphan was left).
  No background job is running.
- **Patched gates:** none for the grades or land_check. The witness stage is the F47-2 simulation copy (F49-1). F49-4 changes only my
  clang pre-gate.
- **Evidence:** address + mnemonic only.
