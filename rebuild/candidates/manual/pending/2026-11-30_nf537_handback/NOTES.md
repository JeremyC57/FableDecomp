# NF537 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF537 (A). Lock owner NF537.
Tools: NF535's tools/, hptools/, tracker/, hp18tools/ copied (agentNF535 -> agentNF537, W501_OWNER NF537). New: tools/edit537.py (exact-once
specs), tools/ifwrap537.py (the OverlappingArea if-wrap transform), tools/cenlist537.py (census source lists), tools/warncmp537.py (strict WARN
sets HEAD v new), tools/fixspec537.py (tracker spec: full self for rows whose Leaf line is a substring), tools/chain1..4.sh (sequential heavy jobs).

## HEAD
- First base (2be84bc5ee, NF535 landed) read 32,214 (work/trk/base1_pre). Superseded after NF536 landed.
- base1 (cc46e1dde1, NF536 landed): REPO_STABLE, agree_pdb 32,226 = the coordinator's figure. Every gate, census, link and tracker run uses it.
  orig/ copies taken after the cc46e1dde1 move (none of my rows is an NF536 row). Probes before it were exploratory and were all rerun.

## Item 1 (F535-1): held for the header lane (held_rows/I1, F537-1, RULINGS_NEEDED NF537-1 / NF537-2)
- 0x00744FB0 includes engine/CThingNoiseFilters.h, whose two operator()s are inline bodies; the object emits them pick-any (129 v 79, 238 v
  180 B, reach y). Root cause (disassembly): in this TU CTCNoise::StatGetInterfaceType is a call (CTCNoise.h's retail branch declares it with no
  inline body), so the HasTC bitset test keeps its range check, and GetDistanceCanBeHeardFrom is a call; retail folds 0x37 and reads +0x44.
- The row also carries a leaf-referenced NEQ copy (GetPBestLeafThing at 0x007461C0, 145 v 154 B: IsIncludedInThingScans' merged `test al,21h`
  v retail's `not cl ; test cl,1`), so any edit to the row is an R502-2 hold unless that copy reads EQ. FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
  fixes it (EQ 154 B).
- Measured variants (held_rows/I1/evidence): ISALIVE only (GetPBestLeafThing EQ, filters still NEQ); row-carried inline StatGetInterfaceType /
  GetDistanceCanBeHeardFrom (0x006A8240's copy EQ 180, 0x006A81F0's 82 v 79, but both filters then inline into GetPBestLeafThing: 245 B NEQ);
  header overlay with the two operator()s declaration-only (hdr/): no filter copy at all; overlay + ISALIVE: no filter copy, GetPBestLeafThing
  EQ, only HEAD's leaf n / reach n IsAwareOfThing NEQ left. Retail evidently compiled the filters out of line in their own TU.
- So the unit is: the header change (F537-1, exact diff in held_rows/I1/evidence/header_change.diff; 0x00744FB0 is the only includer), then
  0x00744FB0 (ISALIVE), 0x006A81F0, 0x006A8240 as held_rows/I1/rows. I may not edit rebuild/include: held.
- 0x00809210 (CThingFilter_ShotFiredByThing in an anonymous namespace) keeps the old pointer NoiseCameFromThing spelling: its PDB names carry a
  per-TU `?A0x` hash (RULINGS_NEEDED NF537-1). Not edited.

## Batch G2 (item 2, 5 rows, one unit 0050ef30)
- 0x005115E0 / 0x00511A10 / 0x00516200 / 0x00516830: the row-local inline OverlappingArea body moved from the early-return form to the
  if-wrapped form of the six EQ sibling emitters; the pick-any copy goes 238 NEQ -> 242 EQ at 0x0050EF30; leaf raw-equal. (A `#pragma optimize("y")`
  around the class did not change the copy: the difference is branch layout.)
- 0x0050EF30: NF533's C2h port (engine/CThingFilter_OverlappingArea.h, `T*` -> `const T&`, GetBoundingInfo pointer stand-in -> the PDB
  QBE reference form) + NF535-1's pick-any form (row-carried `inline` operator() + an anonymous-namespace inline_depth(0) use). Its own copy is
  pick-any, 242 B, the leaf graded (RELOCATION_MATCH, also under LANDVERIFY_STRICT_LEAF=1, HEAD and new).
- See the GATES section for the numbers.

## Batch R3 (item 3, 11 rows; units 0071a810, 006bb1e0, 006bb790, 00a03bf0 {+00a03c20}, 00a04000, 00a040d0, 004fa7f0, 007f6170 {+007f61b0, 0093c4e0})
- F535-5: 0x0071A810's callee moved from the global-scope stand-in DestroyMapwhoNode to engine/CThingMapManager.h's NThingMap::CThingMapManager
  ::RemoveThing(CTCMapwho&) (FABLE_RETAIL_CTHINGMAPMANAGER; the landed 0x0071A730 form); strict loses its SHARED_HEADER_AVAILABLE CThingMapManager.
- NF535's 12 P6 candidates: 8 ported (0x006BB1E0, 0x006BB790, 0x00A03BF0, 0x00A03C20, 0x00A04000, 0x00A040D0, 0x004FA7F0, 0x007F6170), 1 held
  (0x0055EF00, R502-2), 3 not probed (0x00A64C10 made-up struct
  return / header port; 0x007BA4F0 four spellings; 0x0099BDB0 by-value GetSubString, the queued land1011m frame problem).
  - The swapped pair 0x00A03BF0 / 0x00A03C20: argument counts (`ret 0Ch` v `ret 14h`) match PDB Pressed(EInputKey,double) / Held(EInputKey,
    double,double), the table binds them so (witness 0x009F50A0) and two more landed rows declare the same (0x009F5BD0 / 0x009F5170). Not a fold.
  - 0x006BB1E0: CGameTimeManager.h places IsDay() const at 0x006BB2C0 and IsDaySounds first in the Ego_r order (= 0x006BB1E0). Not a fold.
  - 0x00A040D0 follows its landed twin 0x00A04090 (NF133): the first dword is the button stored as a byte at +8; the row-local `bool m_8`
    becomes `unsigned char m_8` (same size and offset): DEBT (NF133 precedent, NF535-5: Ego_r's layout decides a row-local member's type).
  - 0x007F6170 needs its two binders (0x007F61B0 table witness of the old spelling, 0x0093C4E0 untabled) respelled in the same unit, or the old
    spelling would stay a second spelling at 0x007F6170. 0x0093C4E0 had no `// Leaf:` line: added (its unchanged self).
- 0x0093C4E0 is named in T3_PORT_QUEUE column 2 (lines 376 / 1199, the flat-header port): pulled and restored (R505-1), with the unscoped
  class census (every row naming CTCTargetingAI + the includer closure of engine/CTCTargetingAI.h: 58 objects).

## Batch S4 (item 4, 6 rows)
- Pool: NF533's screen533 P6 same-name rows, klass >= CF, still split at base1, minus HOLDS / T3 columns 2-3 / HEADER_QUEUE / live locks:
  186. NF533-1 header test: 43 have no header declaration of the member (or no header). 9 probed (the simplest single-type retypes), 6 ported.
- 0x00A6A540 also binds the untabled pointer stand-in ?AddResource@CResourceList@@QAEXPAVCResource@@@Z for the agree_pdb 0x009FBFE0 (HEAD debt;
  a hand line would split 0x009FBFE0): its row-local CResourceList::AddResource respelled to the header's / PDB reference form (R518-2), same
  pushed address; old-spelling census over the 24 rows naming AddResource.
- Held / dropped: 0x006238A0 (new self already defined by the landed sort helpers 0x006251C0 pick-any NEQ and 0x00625440 strong NEQ),
  0x007BBA50 (bool return changes the leaf), 0x00798DD0 (needs a const operator[] in the row-local container).

## GATES (all on base1 = cc46e1dde1; the ref later moved to 68e04ff954 with only rebuild/manifest/landed_metrics.json and rebuild/COVERAGE.*
changed (find -newer): no include / src / oracles / tests / pipeline file; orig/ cmp-equal to the tree at hand-back, work/HEADNOTE.txt)
- vland strict HEAD = new (root_head): G2 HEADER_POLICY both 5/5 (0x0050EF30 loses SHARED_HEADER_AVAILABLE CThingFilter_OverlappingArea, the
  rest identical WARN sets); R3 identical WARN sets 9/11, 0x0071A810 loses SHARED_HEADER_AVAILABLE CThingMapManager, 0x004FA7F0 gains the
  non-blocking STANDIN_LEAF from the HEAD catalog name in the payload oracle line; graded with the catalog relabel first (oracle name
  ConvertFromOld, root_cat) it reads 0 WARN = HEAD (evidence/vland/004fa7f0_catalog_relabelled.txt); S4 identical 6/6.
- vland STRICT=0: RELOCATION_MATCH / MATCH HEAD = new 22/22. 0x0050EF30 also under LANDVERIFY_STRICT_LEAF=1: RELOCATION_MATCH HEAD and new.
- Leaf raw-equal 22/22 (objcmp; 0x006A8450 by foldcmp532: objcmp's HEAD pick is the PeekTC prefix mismatch, VERDICT EQUAL 94 B).
- .drectve equal 22/22. pk_all --leaf --addrs on every new object: `# leaf` names the self, source_a=yes 22/22, 0 NEQ in 20; 0x00516200 /
  0x00516830 keep HEAD's leaf n / reach n NEQ ?IsIncludedInThingScans@CThing@@QBE_NXZ (HEAD has it too: R525-1 / RHP25-2 debt; HEAD had a
  second NEQ, the OverlappingArea copy, now EQ). No leaf-referenced NEQ anywhere (R502-2).
- Gained copies: only the new selfs (bindings), 0x0050EF30's NOADDR pick-any GetPhysicsTC const (leaf n, reach n; not in the table) and its
  TU-local anonymous-namespace helper. R524-1: no gained `reach y` copy other than the selfs.
- name_gate (full self given for unchanged selfs): one fewer for 13 respelled rows (the self line), 0x0050EF30 5 -> 2 (self + the local
  filter class now the header's), 0x00A6A540 12 -> 10 (self + AddResource), 0x0071A810 7 -> 4 (the CThingMapManager model now the header's);
  unchanged like for like 0x005115E0 / 0x00511A10 / 0x00516200 / 0x00516830 / 0x007F61B0 / 0x0093C4E0 (self unchanged).
- Layout (layout523, R484-1): SAME 19; DIFF names / types only 3 (0x0050EF30: `const C2DBoxI*` -> `const C2DBoxI&` + the empty
  unary_function base, NF533-3; 0x00A040D0 `bool` -> `unsigned char` m_8; sizeof and offsets equal).
- Definer link (EXPECT stated first): G2 unit added 0, control +1 (?UseOverlappingArea), control 2 +1 (NF533's strong C2h form beside the
  pick-any copies: the self); R3 unit added 0 (HEAD's X-only RemoveFromMapwho duplicate unchanged), control +1 (IsDaySounds); S4 unit added 0,
  control +1 (??0CVersion EEKK). All as stated.
- Callee gate (calleegate502, differential + absolute, against u_ALL's rec): PASS 22/22; definer sets (??_7 / ??_G / ??_E) equal 22/22, planted
  control FLAGS 22/22. Slots: 0x0071A810 / 0x007F61B0 / 0x00A6A540 emitted vftables identical HEAD v new (evidence/slots/HEAD_v_NEW.txt).
- Table: every witnessed line re-derives except ?IsThingAttackable@CTCTargetingAI@@QBE_NPBVCThing@@@Z -> 007f6170 (witness 0x007F61B0): TABLE
  delete (R3; no landed object emits it after the unit). New pairs are tabled already (NF517: GetBoundingInfo QBE witness 0x006A7050,
  RemoveThing witness 0x0071A790, IsThingValidTarget witness 0x0093C2F0, AddResource reference witness 0x00A6A670). apply_table --dry:
  misses 0, multi 21 = 21 (all three batches). HAND empty.
- Census (evidence/census): no landed object defines a new self except the ten OverlappingArea pick-any emitters (all EQ at 0x0050EF30 after
  G2, pk --addrs); no landed object outside the units references an old self; the class-scope CTCTargetingAI census (58 objects) adds nothing.
  The untabled AddResource pointer stand-in is still referenced by 0x009AD6E0 / 0x00A25D20 / 0x00A42EA0 (F537-7).
- Tracker (EXPECT first, catalog lines first): u_G2 +1, u_R3 +8, u_S4 +6, u_ALL 32,226 -> 32,241, 15 SPLIT_CLOSED (split_fixable ->
  agree_pdb), 0 NEW_SPLIT. As stated (EXPECTED_MOVES.tsv).
- Hash-keyed lists: datum_witnesses / einit_anchors / einit_thunks / descriptive_names / fold_list name none of the 22 rows; self_symbols lines
  replaced through SELF_SYMBOLS.tsv (0x0050EF30 has none: an add).
- Tests: every row's HEAD test is self-contained (none includes its row); no edited test.

## Disk
- The shared volume filled up during chain4 (0 MB free). I stopped my chain, freed my own superseded work dirs with naming_batch/clean.py
  (base1_pre, R3_run1 / S4_run1, the run-1 tracker sandboxes, probe/, the u_* sandbox rebuild/ copies) and reran the rest (chain5). About 0.7 GB
  free at hand-back; my folder is ~0.5 GB.

## Hand-back notes for the lander
- Rows whose self is unchanged keep their HEAD substring `// Leaf:` lines (0x005115E0, 0x00511A10, 0x00516200, 0x00516830, 0x0071A810,
  0x007F61B0): take their self from RESULTS.tsv / the rec, not from the Leaf text (a substring taken as the self flipped two G2 rows to
  `standin` in my first tracker run; the specs were fixed with tools/fixspec537.py). SELF_SYMBOLS.tsv `leaf_given` carries the literal Leaf text.
- name_gate: for those six rows batches/<b>/evidence/name_gate/SUMMARY.txt shows LEAF_MISMATCH / "give the FULL leaf" (the substring);
  SUMMARY_fullself.txt is the result with the full self (like for like, or fewer for 0x0071A810).
- 0x0093C4E0 had no `// Leaf:` line at HEAD; R3 adds one with its unchanged self.

## Departures (work/DEPARTURES.txt)
- one cp named /dev/stdout as its destination (a no-op copy, redirected); nothing written.
- one status command began with a literal `sleep 0` (zero seconds, no wait).
- chain5 was started with a shell `&` inside a foreground call (not run_in_background); it ran to completion, checked with kill -0.
- chain4 was stopped with TaskStop when the shared volume filled up (0 MB free); its finished parts (u_G2 / u_R3 / u_S4) were kept and the rest
  rerun as chain5. My superseded work dirs were removed with naming_batch/clean.py (no rm).
- exploratory compile probes (work/x1, x2, b2-b4) ran before the second HEAD-moved message on the then-current tree; every gate was rerun on base1.
