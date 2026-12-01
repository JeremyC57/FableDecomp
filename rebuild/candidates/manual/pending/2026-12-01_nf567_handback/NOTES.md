# NF567 notes (2026-12-01)

Pool: 7 rows (POOL.tsv). HEAD history and bases: DATUMS.md. All verdict probes ran at aa96289278 (after HP35), marker checked first;
pk readings use the repo pk_all with --merge-anon --fold-eg (the coordinator's tools change, 266677671b).

## Verdicts (VERDICTS.tsv): header_lane 3, not_naming 2, held 2, ported 0
- **0x00979260 / 0x0097AAE0 (RN561-1 callers): header_lane, F567-1.** The port is drafted and probed: each row moves onto its engine
  header's VIRTUAL_MODEL branch (PDB self, the vector<CThing*> reference, U / M access as the PDBs), the shared C2DVector / CAIBrain /
  CThing chain, and std::sort as a declaration only (stlport/fable_containers.h FABLE_RETAIL_STLP_SORT_FASTCALL), so each object binds
  its own ?A0x-token sort spelling (NF563-1). Leaf raw-equal 130/130 on both.
  - The first form kept a row-local copy of the anonymous comparator. Its full batch gates ran at aa96289278 (evidence/s1_v1_gates):
    strict vland HEADER_POLICY on both sides; non-strict RELOCATION_MATCH on both sides; .drectve gains the compiler's
    /alternatename for the sort.
    - The strict grade named the shared header engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h. That header lacks
      the ctor the callers build in place (FableWin ??0...@QAE@ABVC3DVector@@0@Z), so a row-local comparator would dodge a missing
      header declaration. Hence header_lane.
  - With F567-1's overlay (drafts/ovcmp), the v2 drafts include the shared header. They read raw-equal 130/130, and every gained
    pick-any copy reads NOADDR leaf=n reach=n.
  - Slots: the two landed ??_7 emitters (0x0090313F, 0x0090315B) use 1-slot stand-in models (slot 0 `?v00@`). They have no slot-22
    pair; that is HEAD debt with a non-PDB spelling, so it gets no line (NF561-4).
  - Old-spelling census, 62 compiled objects (evidence/s1_v1_gates/census_spellings.tsv): only the two rows emit the SortCoverThings
    and AAUCThingVector spellings.
  - The batch run dir was cleared (clean.py) after its evidence was copied, because no row lands.
  - name_gate (evidence/name_gate_v2): each caller's sort relocation is graded at its own instance (no twin confusion); 1 FAIL left
    (the token spelling against the target's split_unknown status) v HEAD's 7 / 8 FAILs.
  - RN567-1: the opaque PTargetThing read. RN567-2: the per-path token in table add lines. RN567-3: name_gate on the token spelling.
- **0x00979870 / 0x0097B660: not_naming.** No edit. Each self is already the token-merged std::sort instance, and pk names it as
  # leaf. The merge-representative check POOL asked for is deferred to the callers' unit tracker run. Each split is its caller's stand-in binding, and it closes when the caller lands (NF562-3's shape).
- **0x008424F0: held.** The census came first, as the brief asks: unit = the self + 25 landed binders (23 PAV, 2 PAVCThing), which is
  over the limit of self + 3. Stopped with no draft (evidence/census_008424f0, F567-4).
- **0x008C8180: held, F567-3.**
  - The diff of NF565's 506 v 513 probe showed the cost: with the GetSubDef stand-in reduced to a declaration, the def pointer
    escapes. VC7.1 then reloads it after the "STUCK" string ctor, and the frame grows.
  - The one more form: the real template callee ??$GetSubDef@VCSpecialEffectsDef@@@CDefClassBase@@QBE_N.. with a visible COMDAT body
    (the landed 0x008C9A40 text), and GetEffectFromString declaration only. It reads 506 v 506 with one difference left: the 0x4B key
    slot, [esp+18h] v retail's [esp+1Ch].
  - Exact cause: the key shares the dead effect-index word only when GetEffectFromString's body is visible in the TU.
  - The form's gained GetSubDef<CSpecialEffectsDef> copy reads EQ at 0x00669580 (pk).
- **0x009A6610: header_lane, F567-2.**
  - The header needs the PDB Initialise in CDriveManager.h's PATH branch.
  - The overlay probe reads raw-equal 998/998.
  - The gained base ??_G reads NEQ at 0x009A6B70 unless the row uses FABLE_RETAIL_SINGLETON_INLINE_DTOR; with it, EQ.
  - The slot reader confirms slot 0 of ??_7CDriveManager@@6B@ = 0x009A6E80. R527-1 then needs 0x009A6E80's self respelled to
    ??_GCDriveManager@@UAEPAXI@Z in the same run, and 0x009E4D90 (??1CDriveManager, self the stand-in ??1T@@QAE@XZ), which the gained
    ??_G calls, too.
  - The brief lists this row both in POOL.tsv and under "Not yours" (NF559's held list). I followed POOL.tsv (the HP34 follow-up) and
    left the self alone (NF559: identity untied).

## Hand-back
- No run dirs: no row is ported. relabel.tsv and EXPECTED_MOVES.tsv are empty (no tracker move expected). No CATALOG, DESCRIPTIVE or
  DATUM_WITNESSES lines.
- T3_PULL.tsv: 6 lines, found by tools/t3scan567.py. The scan covers pool rows, S1 grade-JSON targets, table targets the pool rows
  witness, and probe callees. All six are marked pull_and_restore, which is moot because no row lands.
- Overlays (drafts/ovcmp, drafts/ov6610) are probes only. rebuild/include is not edited.
- Locks: 4 taken (0x00979260, 0x0097AAE0, 0x008C8180, 0x009A6610), all released (LOCKS.txt).

## Departures
- Probes compiled at 86aaa11bea before HP35 landed (work/p/9260v1, aae0v1) are screening only. Every verdict probe was re-run at
  aa96289278.
- 0x008C8180's one form compiled twice: the first compile failed on a duplicate CDefinitionManager model from merging the 0x008C9A40
  text; the fix merged the two models, and the form itself did not change.
- 0x009A6610 took two overlay probes: the PATH-branch declaration, then the same draft with FABLE_RETAIL_SINGLETON_INLINE_DTOR. The
  second clears the NEQ base ??_G.
- The s1_v1_gates pk files predate --fold-eg and are labelled so.
- The first S1 batch job started at 03:30Z, found the landing marker at its first check, and exited without output, as designed.
