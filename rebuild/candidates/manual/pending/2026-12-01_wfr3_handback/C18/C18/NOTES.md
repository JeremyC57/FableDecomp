# C18 (wfr3 closure pool, porter W3C18): notes

## For the coordinator (hand steps; no lane tool reads them)
1. No claim line `wfr3-C18` exists yet: land_check pre stops at holds (evidence/land_check_shape.txt); both screens (batch and this
   folder) are OK.
2. T3_PORT_QUEUE line 2757 (nf374) names relocation target 0x00859A20 (CCombatActionBase::FinishAction, column 2) of row 0x008C48A0:
   pull_and_restore (unchanged pair). No T3 line names either row (0x008C48A0, 0x00AC7E10) or any moved target (evidence/T3_SCAN_full.txt).
3. No rulings needed (RULINGS_NEEDED.tsv is header-only).

## Result
- 32 units probed (VERDICTS.tsv, one reason each): **2 ported** (u10, u23), 21 header_lane (u1, u2, u3, u4, u5, u6, u7, u8, u9, u12, u13,
  u14, u15, u18, u19, u22, u25, u27, u28, u29, u30; u3 / u5 / u8 / u12 / u15 are already on HEADER_QUEUE, the rest have exact
  declarations in FOLLOWUPS.tsv), 9 held (u11, u16, u17, u20, u21, u24, u26, u31, u32), 0 not_naming. The pool's T3 / HEADER_QUEUE / HOLDS hits are in work/holdscan.txt.
- One land_scripted run dir, `batches/C18/`, 2 rows: 0x008C48A0 (u10) and 0x00AC7E10 (u23), one unit each; relabel.tsv for 0x00AC7E10
  (catalog COptimisedPrimitive -> QuadricOptimiserInternals::COptimisedPrimitive, as its self moves into the namespace).
- Tracker dry run for the two-row batch (base then new in one session, both REPO_STABLE with one stamp; spec with the batch's own TABLE /
  HAND files via apply_tables and the relabel; evidence/trkdiff_C18.txt): exactly EXPECTED_MOVES.tsv, written first
  (evidence/expected_written_before_run.txt): 0x008D7430, 0x00AC7300, 0x00AC7E10 split_fixable -> agree_pdb; 0x008D81F0 and 0x008C58F0
  split_unknown (2) -> split_fixable (2). 0 new splits. Counts at that base: agree_pdb 32,988 -> 32,991; split_fixable 3,561 -> 3,560;
  split_unknown 6,147 -> 6,145. (An earlier run for the one-row batch, before u23 was added, is kept as *_1row.txt.)
- The coordinator's landing wfm4-TFM-R3 (06:41Z) ran after the dry run: its six table changes touch none of this batch's addresses or
  spellings, orig/ still equals the repo and apply_table --dry still applies cleanly on the live table (evidence/staleness_recheck.txt).

## Route (u10, target 0x008D7430 NCreatureMode::CModeScorpionKingTailPlunge::SetTarget)
- 0x008C48A0 CCreatureAction_ScorpionTailPlunge::FinishAction: HEAD kept a row-local CCombatActionBase (strict SHARED_HEADER_AVAILABLE)
  and a global row-local `struct CModeScorpionKingTailPlunge` with SetTarget(CThing*) / ctor(CThing*). New: the landed twin 0x008C4990's
  recipe (engine/CCombatActionBase.h with FABLE_RETAIL_CCOMBATACTIONBASE_MELEE + FINISHACTION, FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE,
  CThingCreatureBase.h, CTCCreatureModeManager.h ADDMODEPOINTER, CCountedPointer.h VISIBLE_CALLED_CTOR), the target fetched as
  `static_cast<CThingCreatureBase*>(PTarget.Get())`, the mode built from `*PCreature.Get()`. The header-less mode class stays row-local
  under its PDB name `NCreatureMode::CModeScorpionKingTailPlunge` (class key `class`, as the landed 0x008C5860 / 0x008C5800 instantiate
  it), ctor(CThing&) and SetTarget(CThingCreatureBase&) as Ego_r.pdb (release creature_modes.obj S_GPROC32) and Ego_d spell them; base
  CModeBase, pad and sizeof 0xbc unchanged. Self unchanged (agree_pdb); no header edit, no overlay, no test edit.
- The PDB constructor spelling ??0CModeScorpionKingTailPlunge@NCreatureMode@@QAE@AAVCThing@@@Z differs from 0x008D81F0's landed self
  (pointer form): that address moves split_unknown -> split_fixable and closes with the self respell FOLLOWUPS C18-F8.

## Route (u23, target 0x00AC7300 QuadricOptimiserInternals::COptimisedPrimitive::FindTextureTangent)
- 0x00AC7E10 FindFaceTextureTangents: HEAD modelled COptimisedPrimitive (a 12-byte CRetailVector at +0x10), COptimisedVertex and
  COptimisedFace locally as global classes (strict SHARED_HEADER_AVAILABLE). New: the landed 0x00AC7CB0 GetFaceNormal recipe
  (engine/COptimisedPrimitive.h with FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS + engine/QuadricOptimiserTypes.h, COPTIMISEDFACE).
  The self moves to the Ego_r.pdb private ?FindFaceTextureTangents@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedFace@2@@Z,
  which 0x00ACA830 already binds (C03-2: the row's own stand-in class renamed with the callee), and the call binds the PDB
  FindTextureTangent. First probe RELOCATION_MATCH. name_gate FAIL (6) -> PASS.
- u24 (0x00ACD900, the sibling DetectFoldOver) was probed the same way twice and grades DIFFER(83v83) (header CArray subscript colouring):
  parked in drafts/00acd900.cpp, held (FOLLOWUPS C18-F11).

## Gates (batches/C18/evidence; per row unless stated)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS for both rows on both sides (vland/). Strict (r449d): HEADER_POLICY ->
  RELOCATION_MATCH / PASS for both rows (strict/).
- objcmp: leaves RAW_EQUAL 239/239 (0x008C48A0) and 155/155 (0x00AC7E10), relocation offsets equal; `.drectve` equal (SUMMARY.txt). Each
  Leaf is defined by its new object (exact).
- Neither row is rename-only (defined COMDAT sets change; 0x00AC7E10's self changes), so the full gates.
- 0x00AC7E10 specifics: callee diff exactly the one FindTextureTangent pair; pk neq 0 both sides, the made-up ??A CRetailVector copy replaced by
  the header's ??A CArray<COptimisedVertex> (NOADDR, reach n; DEBT C18-D5); link C18b 0 new duplicates (expected counts written first,
  link_C18_expected.txt): HEAD leaves the global FindTextureTangent and the PDB FindFaceTextureTangents unresolved, new resolves both; one
  duplicate not stated beforehand and equal on both sides: ?GetFaceNormal defined by both control objects 0x00AC7CB0 and 0x00ACA830 (a
  pre-existing pair between two landed rows, not this batch); C18bplant 2 / 2 = that pair + the planted leaf. laymove
  (layout/laymove_00ac7e10.tsv) SAME_OFFSET on every line (Vertices +0x10, vertex Position +0 / TextureCoord +0x18 / sizeof 0xb8, face
  VertexIndices +0 / UTangent +0x24 / VTangent +0x30 / sizeof 0x48). Census (census/oldspelling_census_00ac7e10.txt): the old callee
  spelling is emitted only by this row -> 1 delete + 1 add. HEAD test is a self-contained model (DEBT C18-D4).
- name_gate (0x008C48A0): HEAD FAIL (4) -> new FAIL (3): SHARED_HEADER_AVAILABLE CCombatActionBase and the three agree_unverified DEBT lines gone; left
  the LowerBound split_unknown line (unchanged pair) and LOCAL_CLASS for the two header-less classes (DEBT C18-D2).
- purity: genuine both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf: neq 0 HEAD and new. Renamed copies: ??1 CCountedPointer<NCreatureMode::...> now reads EQ at landed 0x008C5860, DeleteData EQ
  at 0x008C57E0, ??0 EQ at 0x008C58F0 (leaf-referenced, as at HEAD), LowerBound EQ; gained ?Get@?$CIntelligentPointer@VCThingCreatureBase@@...
  NOADDR reach n (DEBT C18-D3). Every shared CCountedPointer COMDAT is selection Any in the new object and in the owners 0x008C5860 / 0x008C5800.
- Definer link (expected counts written first, link_C18_expected.txt; owners 0x008C5860, 0x008C5800, 0x008C58F0, 0x008D81F0, 0x008D7430
  as HEAD objects): C18 0 / 0 duplicates; HEAD unresolved the two global stand-ins; new unresolved only the PDB ctor spelling (SetTarget resolves
  against 0x008D7430). C18plant 1 / 1 (the planted leaf). All as stated; one line not stated beforehand, equal on both sides:
  `?v00@CModeScorpionKingTailPlunge@NCreatureMode@@UAEXXZ` unresolved, from 0x008D81F0's own vftable model (not this row).
- Callee pairs: differential (callee/008c48a0_diff.txt: exactly the three moved pairs) and absolute (rederive.tsv: the three stand-in lines
  GONE, three new pairs untabled -> adds, every other pair tabled under another witness).
- Layout (laymove r3, layout/laymove.tsv), SAME_OFFSET on every line: CCombatActionBase PCreature +8, PTarget +0xa8, sizeof 0x114 (276) both;
  CCreatureAction_ScorpionTailPlunge sizeof 276 both; the mode class sizeof 0xbc (188) both.
- Old-spelling census (census/oldspelling_census.txt): mangled tokens and source spellings over rebuild/src, include, tests, oracles: the
  three old spellings are emitted only by this row -> 3 deletes, no rewitness; 3 adds (TABLE_CHANGES.tsv). HAND_TABLE_CHANGES.tsv empty.
- apply_table --dry (both rows): delete 4, add 4, misses 0, multi-target 21 -> 21 (sandbox copy and again on the live repo table after the
  06:41Z landing, apply_table_dry_repo.txt).
- Hash-keyed lists (hash_lists.txt): neither row's row_sha1 nor address in datum_witnesses / einit_anchors / einit_thunks; no landed row
  includes a batch source.
- T3 (T3_SCAN_full.txt, both rows and every relocation target): line 2757 only (T3_PULL.tsv). No open claim / lock names a row.
- Staleness (staleness_recheck.txt): see Result.
- Tests: none edited; the HEAD test is a self-contained behaviour model (DEBT C18-D1, R-WFB1-TEST).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane with exact declarations in FOLLOWUPS.tsv: u1 (F1), u7 (F2), u9 (F3), u14 (F4), u22 (F5), u25 (F6), u30 (F7), u6 (F10),
  u27 (F12), u28 / u29 (F13), u13 (F15), u2 (F16), u4 (F17), u18 / u19 (F18); already on HEADER_QUEUE: u3 (F557-4 / F563-3), u5 (F531-1),
  u8 (F552-3), u12 (F555-2), u15 (F569-16).
- held: u24 (two DIFFER probes, F11); u26 (the headers declare both its self and the callee: a port is open, not attempted this round);
  u11 / u16 (stand-in selves of header-less classes whose self respell is the unit); whole-row migrations of header-served classes (u17, u20,
  u31, u32); u21 (retype of a row-local CWorld view: the C04 / C06 pull pattern).
- F14: a coordinator finding outside this batch (0x00AC7CB0 and 0x00ACA830 both define GetFaceNormal).
- Follow-ons of u10: F8 (respell 0x008D81F0's self to the PDB CThing& form; closes it), F9 (a shared NCreatureMode_CModeScorpionKingTailPlunge.h).

## Process notes
- Tools are C17's (copied, folder renamed); chainC.sh / trkrun.sh fixed for C18 (a first chainC run still named C17 and wrote only empty
  outputs into this folder, removed with clean.py). Triage read the newest tracker dump on disk (lwm4t/trk/after.json, read only); the
  dry run took its own base. work/binders.txt was first written to the session scratchpad by mistake and moved here.
- Every lock, orig copy, compile and tracker step checked LANDING_IN_PROGRESS first; one compile job at a time; one tracker dump at a time
  (compacted, then cleaned). Lock 0x008C48A0 taken and released (LOCKS.txt).
- No rm, rmdir, sleep, kill, git, or writes outside this folder; compile dirs, sandboxes, objects and dumps removed with clean.py.

C18-F8 (coordinator note, landing 2026-12-02): landed row 0x008E37C0 defines the CThing& ctor strongly as an emission stub (lines 123-126); the F8 respell must remove or inline that stub in the same unit, or it adds an LNK2005 duplicate.
