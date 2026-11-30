# NF540 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF540 (A). Lock owner NF540.
Tools: NF538's tools/, hptools/, hp18tools/, tracker/ copied (agentNF538 -> agentNF540, W501_OWNER NF540, screen538 own-lock owner NF540). New:
tools/catflags.py (recheck.py's catalog-flag rule), tools/probe540.sh (probe with catalog flags), tools/job_cen540.sh (census: compile, llvm-nm,
optional pk --addrs, object removed after reading, compile failures listed, never read as "no definer"). tools/PATCHES/job_obj.sh.{md,diff}:
hptools/job_obj.sh now compiles every object with its address's catalog CompilerFlags (NF538's 876 v 889 /GS case). The first gate run
hit a syntax slip in that patch (no objects); it was stopped by PID, its outputs cleaned, and every gate below is from the rerun.

## HEAD
- Coordinator "HEAD moved" (04af4dcb90, NF537 + NF538 landed, agree_pdb 32,256). Marker absent before the base. base1 (work/trk/base1):
  REPO_STABLE, agree_pdb 32,256 = the coordinator's figure. orig/ copies taken after the move; the pulled / held files reused (NF536 B1's
  0x0064E1E4 / 0x0064E24F rows, NF538's held 0x00B50C80 / 0x00550A70) have origs (source + test) byte-equal to this HEAD.
- Probes run before the move (item 1) were discarded: a pk read the table mid-write. All evidence is from after the move.

## I1 (item 1, F538-1): 0x007634E0, 1 row
- NF532-1 form: `inline NShape::CShape::~CShape() {}` after the includes. pk --addrs (new): ??_GCShape EQ 63 B at 0x00764FC0 (was NEQ 30 B);
  gained ??1CShape@NShape@@UAE@XZ EQ 43 B at 0x00764F70 (pick-any; not only 0x00761BD0: no NF529-1 case). ??_GCClosedShapeBase /
  ??_GCSubdivisionTriangle stay NEQ 30 B (leafref n, reach n), HEAD's own and identical HEAD v new (objcmp lists only the ??_GCShape body): DEBT.
- vland strict RELOCATION_MATCH HEAD and new; leaf raw 627/627; .drectve equal; name_gate FAIL(2) = FAIL(2).
- Link: unit +0 (X = 0x00764F70, the ??1CShape definer); control +4, not the +1 written first: the plant duplicates every strong symbol of
  the object (the leaf + the three same-TU strong copies FractureShape / IsLineIntersectingWithOthersInList / IsTriangleWithPointsInside);
  evidence/link/EXPECT_note.txt.
- Slots: the 9 same-witness slot pairs (??_ECShape -> 0x00764FC0 etc.) reproduce from the new object; no table change.
- Census (79 NShape sources at HEAD, pk --addrs; work/cen_I1 + cen_I1b): ??_GCShape emitters 0x00761F40 / 0x00764F70 / 0x00765080 / 0x00765370
  all EQ; 0x007634E0 was the only NEQ one. ??1CShape emitters 0x00764F70 / 0x00765080 / 0x00765370 EQ.
- DEBT.tsv proposes removing DEBT_BY_CLASS.tsv line 500 (NF538-2). T3 3182 / 3184 / 3185 name 0x007634E0 only in their reason text (other
  addresses in column 2): not answered, nothing to pull.

## U2 (item 2, NF536-3): 0x00657037 + 0x0064E1E4 + 0x0064E24F, one unit
- 0x00657037 onto stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY) and NParticleEngine::CParticleEmitter; the self
  is an explicit instantiation of the member (0x00443F90's form). Self -> the Ego_r + FableWin one-argument resize. The ctors are NF536's B1
  files unchanged.
- The pragma: "y" off / "s" on placed after the includes (F519-3) and `optimize("y", on)` at the end of the TU. Without the trailing pragma
  the TU's compiler-generated ??_G?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAEPAXI@Z is a 31-byte frame-pointer copy that
  reads NEQ at 0x006548A5 (a landed self: NF536-1 / NF532-4 hold); with it the copy is 28 B EQ. RULINGS_NEEDED NF540-1.
- vland strict and non-strict RELOCATION_MATCH for all three (ctors HEADER_POLICY -> RELOCATION_MATCH strict); leaf raw 50/50, 107/107,
  87/87; .drectve equal; name_gate 0x00657037 FAIL(4) -> FAIL(2), ctors FAIL(7) -> PASS.
- Gained copies: ??0 / ??_G / ??_7 of the namespaced CIntelligentPointer EQ or data; ??1?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAE@XZ
  is a 5-byte jmp thunk, NEQ at its table address 0x00A01C10 (leafref n, reach n). 15 landed objects define the same copy (0x00652FA4, the
  table line's witness, among them), byte- and relocation-identical (evidence/census/dtor_copy_identity.txt). 0x00A01C10 is fold_list.tsv line 2 (retail folds the dtor
  into ??1CBaseIntelligentPointer). R524-1 lets it land, but land_check stage_pk flags it under NF532-4 (gained NEQ at a table
  address): RULINGS_NEEDED NF540-6, DEBT.tsv line 4.
- Link: unit +0, control +1 (the plant 0x0064E1E4's ctor). Slots: new objects 5 slot pairs, none missing; the emitters' 7 other-spelling
  pairs (F536-13 placeholders) not added (R527-1).
- Census (103 sources naming CParticleEmitter + CIntelligentPointer, HEAD, pk --addrs; evidence/census): the un-namespaced ??_7, the old
  two-argument resize and the old self are emitted only by 0x00657037; ?Resize@CRetailEmitterVector is still referenced by 0x00651A7E,
  0x00652F0A, 0x0065431D; ?Reserve by 0x00654258; nothing else defines the new self.
- Table: TABLE add (new one-argument resize -> 0x00657037, witness 0x0064E1E4); replace line 13876 (two-argument resize, same count at the
  folded 0x00656F6D, RULINGS_NEEDED NF540-2); delete line 8793 (un-namespaced ??_7: no other emitter; the namespaced pair is in the table
  under 0x0079D020). HAND rewitness ?Resize@CRetailEmitterVector -> 0x00657037 to 0x00651A7E.
- Catalog relabel 0x00657037 -> std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize. HEADER_QUEUE 74 (F536-13) names
  0x00657037 for its un-namespaced ??_E; the port answers that part only (note, queue item not edited). HOLDS 150 closes.

## W3 (item 3, F538-2 / F538-3): two units
- Attempt 1 (NF538-1 demote form) failed for both definers: 0x00BB6B50's leaf raw-unequal 136 v 136 with a declaration-only AddWeatherMask,
  0x005502E0's leaf 1300 v 1288 with a declaration-only ctor (evidence/attempts).
- Attempt 2, the NF535-1 / NF537-3 pick-any form:
  - unit 00550a70: 0x00550A70 (NF538's respell) defines its self `inline` + an anonymous-namespace inline_depth(0) use; 0x005502E0's body
    `__declspec(noinline) inline`. Copies: 0x005502E0 EQ 265 at 0x00550A70, 0x0064E978 EQ (census pk), 0x00550A70's own. HEAD's link already
    had this name as a duplicate (strong 0x005502E0 v pick-any 0x0064E978); the new set drops it.
  - unit 00b50c80: 0x00B50C80 (NF538's respell, unused argument unsigned long) defines its self `inline` + an emitting use; 0x00BB6B50's
    stand-in body is replaced by 0x00B50C80's body over the header offsets (row-local model gains the members), `__declspec(noinline)
    inline`, EQ 59 B at 0x00B50C80. 0x00BB6B50's own self is also respelled to the Ego_r + FableWin ERenderPassType spelling
    (engine/CEngineRenderEnums.h; no header declares the class).
- vland strict: HEADER_POLICY both sides for the row-local rows (not worse); non-strict HEAD and new: 0x00BB6B50 RELOCATION_MATCH,
  0x00B50C80 MATCH, 0x005502E0 RELOCATION_MATCH, 0x00550A70 RELOCATION_MATCH. Leaf raw 136/136, 59/59, 1288/1288, 265/265; .drectve equal.
  name_gate 9->8, 3->2, 1=1, 13->12.
- Link: unit +0; control +1 (0x00BB6B50's RenderSubPrimitive); control 2 (a strong owner added to the pick-any unit) +1 each for 0x00550A70
  and 0x00B50C80 (NF537-3's check).
- Slots: 0x005502E0 emits two self slot pairs the table lacks (?GetType@C3DAnimationState -> 0x00550880, ?Validate@C3DAnimationState ->
  0x00A3BE10; HEAD's object has them too): TABLE adds (R495-2), 1 spelling before and after. Other-spelling pairs not added (R527-1).
- Table: 0x00BB6B50's AddWeatherMask K line reproduces; no old-self lines exist. One pre-existing missing pair, ??0C3DAnimationBlendState@@QAE@XZ
  -> 0x004C2DD0 from 0x005502E0's leaf (HEAD too), is not added: the symbol is bound to 0x00C59BA0 already (R525-2: no two-target).
- RULINGS_NEEDED NF540-3 / NF540-4. HOLDS 157 / 158 close.

## P4 (item 4): 10 rows
- Signature respells inside row-local models whose class header declares the new spelling or no such member (NF533-1): 0x006E8730 (STLport
  vector<long>, private const), 0x009EB690 / 0x009EB8E0 (STLport vector<CGenericVar>), 0x00BE03A0 (engine/CCountedPointer.h), 0x009B05F0
  (vector<CWideString>, protected), 0x00A2D5F0 (const C3DAnimationInfo* AnimInfo, the header's member), units 00a3c310 (+ binder 0x00A9F0D0,
  pointer -> const reference, R489-3) and 0091d820 (EScriptAIPriority from its header; + 0x0095A890, RULINGS_NEEDED NF540-5).
- The census found 0x006EAE20 defining 0x006E8730's new self (FABLE_FORCEINLINE on engine/CCombatManager.h, pick-any, EQ 87 B at 0x006E8730):
  a strong self added a duplicate (evidence/attempts). 0x006E8730 now uses the pick-any form (a friend helper in an anonymous namespace emits it).
- vland strict HEADER_POLICY both sides (row-local models), non-strict RELOCATION_MATCH HEAD and new for all ten; leaf raw-equal 10/10;
  .drectve equal 10/10. pk HEAD v new: no new NEQ copy; 0x009B05F0 keeps HEAD's leaf-referenced strong NEQ stand-in InsertGrow (HP31-1 debt,
  unchanged HEAD v new). Gained copies EQ (??A vector<long> at 0x0040F220, the CCountedPointer<CBankFileAsyncEntry> ??1 / ??4 at 0x009C9FC0 /
  0x00A5F6D0, landed selfs) or NOADDR leafref n / reach n.
- Link (X adds 0x006EAE20, 0x009C9FC0, 0x00A5F6D0): unit +0, control +1.
- Table: replace 0x00A9F0D0's AddCombinationBlend pair (pointer -> const reference) and 0x0095A890's EnemyCreatureBase::Initialise pair (QAE ..JJ
  -> the PDB spelling); both new pairs are already in the table under other witnesses. Census (112 sources, llvm-nm): no other emitter of any
  old spelling; the new selfs are referenced only by their binders (and 0x006EAE20's pick-any copy).
- 0x0091D820 stays split: 0x0096A250's stand-in binds ?base_init@@YIXPAUC@@@Z there (F540-2, header-lane).

## Item 5
- Seven leads below CF; no second source on this machine. None respelled (FAMILY_YIELD.tsv).

## Trackers
- Base work/trk/base1 (REPO_STABLE, agree_pdb 32,256). One sandbox per batch, catalog lines first, table_add files with a header line
  (trk_sandbox25 skips line 1; the first run dropped U2's rewitness and W3's first add, so it was rerun as job_trk2.sh, sandboxes
  work/trk/u2_<b>). All four REPO_STABLE; NEW_SPLIT 0 in every batch (evidence/tracker/trkdiff.{txt,tsv}).
- I1: no record changes (agree_pdb 32,256 = 32,256): a copy fix, the self spelling is unchanged.
- U2: 32,258 (+2). 0x0064E1E4 / 0x0064E24F SPLIT_CLOSED. 0x00657037 split_unknown -> split_fixable (3 spellings: the new resize, self;
  ?Resize@CRetailEmitterVector from 0x00651A7E and ?Reserve from 0x00654258, two landed stand-ins of other rows: not closable here).
  0x0125A26C narrowed 3 -> 2. 0x00656F6D CHANGED (2 = 2; the replaced line, RULINGS_NEEDED NF540-2).
- W3: 32,259 (+3). 0x00550A70 / 0x00B50C80 SPLIT_CLOSED; 0x00BB6B50 rtti_identified -> agree_pdb; 0x00550880 / 0x00A3BE10 CHANGED by the
  two R495-2 adds (1 spelling = 1, agree_pdb kept). 0x005502E0 has no move (its self is unchanged).
- P4: 32,264 (+8). 7 SPLIT_CLOSED + 0x0095A890 rtti_identified -> agree_pdb. 0x0091D820 narrowed 4 -> 2 and stays split_fixable: the
  second spelling is 0x0096A250's stand-in ?base_init@@YIXPAUC@@@Z (F540-2, header-lane). 0x00A9F0D0 (binder) has no move.
- Expected total: +13 agree_pdb, 32,256 -> 32,269 (EXPECTED_MOVES.tsv), contingent on RULINGS_NEEDED NF540-1..5.
- Late P4 census (P4b: 37 HEAD sources naming CheckDependencies / CAnimationData, 0 compile failures): the old spellings are defined only
  by the rows themselves, the new ones referenced only by their binders 0x009B08C0 / 0x00A26730 (evidence/census/P4b_census.txt).

## Hash-keyed lists
- No row has a line in datum_witnesses.tsv / einit_anchors.tsv / einit_thunks.tsv, and no landed row includes any of the 18 Sources
  (DATUMS.md). Nothing to replace. NAME_FIXES.tsv: one line, 0x00657037's PDB resize over the stand-in ?Resize / ?Reserve@CRetailEmitterVector spellings four landed
  NPlayerGui rows bind (0x00651A7E, 0x00652F0A, 0x0065431D, 0x00654258); a port, not a text respell (F540-4).

## Tests
- Every row's test is unchanged (orig = repo). The tests are standalone behavioural harnesses: none includes a row source or names a
  mangled self, so the signature respells (0x00BB6B50's ERenderPassType parameter, 0x00A3C310's const reference, 0x00A2D5F0's pointer
  ctor, ...) do not touch them.

## HEAD drift (checked before lock release)
- $S/LANDING_IN_PROGRESS absent; all 18 orig/ sources and tests cmp-equal to the repo; reloc_bindings.tsv last written 14:57 UTC,
  before every apply_table --dry (15:31). descriptive_names.tsv has no line for any of the 18 addresses (DESCRIPTIVE.tsv header-only).

## Rulings -> rows -> agree_pdb (what a refusal removes)
| ruling | rows | agree_pdb |
|---|---|---|
| NF540-1 trailing optimize("y", on), NF540-2 callee replace at 0x00656F6D, NF540-6 gained ??1 thunk (NF532-4) | U2: 0x00657037, 0x0064E1E4, 0x0064E24F | +2 |
| NF540-3 pick-any ctor (strong definer 0x005502E0 made noinline inline) | W3 unit 00550a70: 0x00550A70, 0x005502E0 | +1 |
| NF540-4 0x00BB6B50 row-local model + body, own self respell | W3 unit 00b50c80: 0x00B50C80, 0x00BB6B50 | +2 |
| NF540-5 `virtual` on the row-local Initialise declarations | P4 unit 0091d820: 0x0091D820, 0x0095A890 | +1 |
| none new (NF535-1 / NF537-3 precedent: another landed row, 0x006EAE20, already defines it pick-any) | P4: 0x006E8730 | +1 |
| none | I1: 0x007634E0 (copy fix, no move); P4: 0x00A3C310 + 0x00A9F0D0, 0x009EB690, 0x009EB8E0, 0x00BE03A0, 0x009B05F0, 0x00A2D5F0 | +6 |
- Stop-rule edge: 18 rows ported (>= 15). If both NF540-3 and NF540-4 are refused, 14 remain.
