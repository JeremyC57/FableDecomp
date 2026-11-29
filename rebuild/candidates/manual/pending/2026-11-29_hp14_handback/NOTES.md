# HP14 (2026-11-29) notes

## DEPARTURE (repo write, needs the coordinator): a stray symlink in the repo
- While building my sandbox roots, a loop `ln -s $R/.github root_X/.github` ran twice for root_head (the glob `.git[a-z]*` and the
  explicit `.github` both matched), so the second `ln -s` followed the first link and created
  `/home/user/FableDecomp/.github/.github -> /home/user/FableDecomp/.github` (a symlink inside the repo). I cannot remove it (no `rm`;
  clean.py refuses paths outside my folder). **Coordinator: please delete `/home/user/FableDecomp/.github/.github` (an untracked
  symlink) before any commit.** No other repo path was written.

## Setup
- work/inc_head, work/inc_new: copies of rebuild/include at start (diff -r equal to the repo). work/root_head, work/root_new: symlinked
  repo roots with rebuild/include, rebuild/build and work/ pointing into this folder (HP13's form). Tools: HP13's copied, agentHP13 -> agentHP14.
- The coordinator removed the stray `.github/.github` link (20:4x). From here every root symlink is made with `ln -sfn`, and after each
  root build `find /home/user/FableDecomp -newer $A/BRIEF.md -maxdepth 3 -not -path '*/.git/*'` is checked. The first check (after the
  removal) listed only `.github` (the removal's mtime), `.git`, and rebuild/oracles/{datum_witnesses,reloc_bindings,self_symbols}.tsv
  (the coordinator's HP13 landing, not mine: I write none of them).
- Departure: the item 1 clang precheck (pre.sh, 4 rows) ran while my VC7.1 control probe compile was still running (one job each); recorded.
- Coordinator note (pk_all --leaf): my one R502-2 pk_all run (0x00724F80 new object) passed --leaf; its '# leaf' header names ?OnCreate@CTCPhysicsControlled@@UAEXXZ, the row's self.
- Departure: one shell line contained `sleep 0` (a no-op, no wait) while writing SLOTS.md; recorded.
- Item 1 definer link, stated before the run (R504-8): unit set (64 census objects + 4 new unit objects) v HEAD set: 0 duplicates added; control (+ a copy of the new 0x007232E0 object): exactly +1, ?OnCreate@CTCPhysicsLight@@UAEXXZ (its one strong external definition). HEAD should leave ?OnCreate@CTCPhysicsStandard@@QAEXXZ unresolved; new resolves ?OnCreate@CTCPhysicsStandard@@UAEXXZ (0x00724010's object is in the census set).
- Item 1 tracker, stated before the run: the four selves move to agree_pdb (or narrow), 0x00724010 loses its QAE spelling (2 -> 1 if no other binder), 0 NEW_SPLIT.

## Item 1 (F506-2): CTCPhysicsBase's slot list + the four letter units: DONE
- Header (HEADERS/rebuild/include/engine/CTCPhysicsBase.h, HEADERS.diff): in the flat (default) branch, opt-in
  FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS: `class CTCPhysicsBase : public CTCBase` (the polymorphic retail CTCBase, FABLE_RETAIL_CTCBASE from
  the includer, #error otherwise; included before the pack push) + the class's own 80 declarations copied verbatim from the retail branch
  (tools/patch_ctcpb.py); the flat `__vftable` / `sub` / `_pad_0x08` words and their two asserts sit under the macro's #else / #ifndef.
  SLOTS.md has the probe proof (97 of 97, control slot 4 DIFF, the row-model probe puts the three letters at slots 4 / 31 / 87).
  RHP8-2 control: the macro without FABLE_RETAIL_CTCBASE fires the #error (clang -fsyntax-only, evidence/i1/errctl_clang.txt; the VC7.1
  /Zs of the same 2-line TU ran over 2 minutes under Wine and I stopped it: its own PID, recorded).
- equiv_check (S = this folder): closure (hclosure) 782 rows; inc_head v inc_new 0 differ; planted token in CTCPhysicsBase.h flags 767;
  the 15 that do not flag reach the header only through retail branches of CTCPhysicsStandard.h / CTCPhysicsRigidBody.h /
  CTCPhysicsNavigator.h they do not define (evidence/i1/equiv_noflag.txt). pin_asserts: 0 pins (every assert already _AT).
- Rows (NF506 V3_hold's letter edits + the two defines; orig = HEAD, checked): layout HEAD v new (clang record layouts) every named field at
  its offset, sizeof equal (evidence/i1/layout). Grades HEAD v new (strict): 0x007232E0 RELOCATION_MATCH PASS / same, 0x00723320 MATCH
  PASS / same, 0x00723360 RELOCATION_MATCH PASS / same, 0x00724F80 HEADER_POLICY both (identical 3 warnings; STRICT=0 RELOCATION_MATCH
  PASS both). Leaves raw-equal; objects: SECTIONS_EQUAL with only the self renamed (three rows); 0x00724F80 also UND QAE -> UAE
  CTCPhysicsStandard::OnCreate. pk_all --leaf on 0x00724F80's new object: 0 NEQ (1 NOADDR row-local copy). No `??_7` / `??_G` emitted.
- Callee check (evidence/i1/callee.tsv): differential: three rows pairs_same, 0x00724F80 one pair changes (QAE stand-in -> the PDB self
  of 0x00724010, SELF). Absolute: 0x007232E0's CTCPhysicsBase_Calls stand-in stays DIFF_AT_LANDED (HEAD debt, DEBT.tsv).
- Table: one delete (TABLE_CHANGES.tsv); no line of the four rows in datum_witnesses / einit_anchors / einit_thunks.
- Census (R507-3): text census 34 + 35 sources, 8 + 20 tests (union 64 sources incl. the definer 0x00724010, 27 tests; group count for
  closure-only rows: 0, stated before compiling: every closure row of CTCPhysicsControlled.h names the class). Objects read
  (evidence/i1/census_spellings.txt): no census source defines or binds an old or new spelling of the four selves; only 0x00724010
  defines ?OnCreate@CTCPhysicsStandard@@UAEXXZ; the tests define their own flat QAE copies (TU-local test executables).
- Definer link (evidence/i1/link): HEAD v new 0 duplicates added; control +1 exactly as stated (?OnCreate@CTCPhysicsLight@@UAEXXZ);
  HEAD leaves ?OnCreate@CTCPhysicsStandard@@QAEXXZ unresolved, new resolves the UAE spelling (unresolved 555 -> 554).
- Tracker (evidence/i1/tracker, REPO_STABLE): 5 addresses -> agree_pdb (0x007232E0, 0x00723320, 0x00723360, 0x00724F80
  agree_unverified -> agree_pdb; 0x00724010 split_fixable 2 -> 1 spelling, agree_pdb), 0 NEW_SPLIT. agree_pdb 31,882 -> 31,887.
- T3: nf372's 0x00724010 line is what unit hp14_ctcpc_oncreate answers: T3_CLOSED.tsv (R504-3). No other T3 line names the four.
- Units: UNITS/hp14_ctcpl_oncreate, hp14_ctcpl_resetposition, hp14_ctcpl_move, hp14_ctcpc_oncreate (each needs the header first).

## Item 2 (engine/CThing.h route for 0x004C7E50): BLOCKED (measured; no CThing.h text change needed or made)
- engine/CThing.h already declares `CScriptThing GetScriptThing() const;` (the PDB ?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ) under
  FABLE_RETAIL_CTHING_STATEACCESS, nested in FABLE_RETAIL_CTHING. The collisions are the rows' own models. Syntax-only pass (clang, each
  HEAD row with the two macros + `#include "engine/CThing.h"` at the top; evidence/i2/collisions.txt):
  - 0x008A7D60: 1 error, its local `class CCharString` against fable_string.h (CThing.h includes it).
  - 0x0089F910, 0x008D1B80, 0x008D1DD0, 0x008D21B0: 4 errors each, the local component-map model: `enum ETCInterfaceType`
    (engine/ETCInterfaceType.h), a local `pair`, the explicit `CVectorMap<ETCInterfaceType, CTCBase*>` specialization (engine/CVectorMap.h's
    template is instantiated by CThing.h first) and its `Finish` member (not in the shared CVectorMap), and 0x0089F910's local `class CThing`.
- Pilot 0x008A7D60 (one attempt; evidence/i2/008a7d60_pilot.cpp): local CCharString and CThing_Retail dropped for CThing.h's
  (FABLE_RETAIL_CTHING + _STATEACCESS). Grades: strict HEADER_POLICY both (the same CWorld / CGameScriptInterface warnings, no CThing line);
  STRICT=0 RELOCATION_MATCH PASS both; leaf raw-equal 151 B; the callee turns into the PDB ?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ.
  HELD: the row's own strong stand-in body FindThingsWithScriptName (0x005ED860, deliberately a stand-in; pk NEQ, leaf-referenced, at HEAD
  too) is re-mangled with `CThing` in its vector type, so the new object gains non-PDB strong / pick-any symbols (R499-3b) and is not
  symbol-identical to HEAD (R502-2 / RHP13-2 do not clear it). Lock taken and released.
- Route (HOLDS.tsv): (a) the component-map prerequisites first: the four rows' local ETCInterfaceType / pair / CVectorMap<..> models onto
  engine/ETCInterfaceType.h and engine/CVectorMap.h (the `Finish` member is a CVectorMap.h add or a row-side rewrite: header lane); (b)
  0x008A7D60 needs its 0x005ED860 stand-in body out of the row (a declaration of the real CThingSearchTools / world search member, so the
  vector type never enters a strong symbol) before the CThing port; then one unit of the five, all binding the PDB self (R489-3 retype for
  the three CGameScriptThing rows).
- Item 3 definer link, stated before the run: namers 0x0049EA10 / 0x004A3740 / 0x0064499C / 0x0064CA15 / 0x00688360 / 0x0055D490 + callee definers 0x006441BE / 0x00643E09 / 0x0064E019 (HEAD compiles) with the unit's HEAD v new objects: HEAD carries ?Run@T@@QAEXXZ in 3 unit objects (2 duplicate lines), new removes them, 0 added; control (+ a copy of the new 0x00437840 object): exactly +1, ?IsMiniMapFinishedClosing@CPlayerGui@@QBE_NXZ (its one strong external; the ??C CCountedPointer copy is pick-any).
- Item 3 tracker, stated before the run: 0x004374F0 / 0x00437840 / 0x00437860 / 0x004378D0 split_fixable -> agree_pdb (each 2 -> 1 spelling: the callers already bind the PDB self), 0 NEW_SPLIT.

## Item 3 (MiniMap rest): 4 of 11 landed-ready -> STOP RULE (fewer than 6); sub-shapes written
- Unit hp14_minimap_3 (UNITS/), the 0x00437830 template, no header change (selves and callees all declared already: CPlayerGui.h
  ISOPEN_PASS26 / MINIMAPREGIONLOAD / HP13_DECLS / CONTROL_CREATURE_INPUT_PASS27, CDrawMiniMap.h HP13_DECLS): 0x004374F0 IsOpen,
  0x00437840 IsMiniMapFinishedClosing, 0x00437860 IsMiniMapActive (ready since HP13's decls), 0x004378D0 ToggleMiniMapCentering. Every
  self and callee spelling in both PDB sets. Clang prechecks PASS (rows and landed tests; evidence/pre_i3.log).
- Grades (strict) HEAD v new: 0x004374F0 HEADER_POLICY (GENERIC_STRUCT module=C3DMeshInfo) -> MATCH PASS; the three forwards
  RELOCATION_MATCH PASS both. Leaves raw-equal. Objects: self DEF old -> PDB; UND stand-in Run_<addr>@Sub -> the callee's PDB self; one
  pick-any ??C CCountedPointer<CDrawMiniMap> operator-> copy per forward (pk_all --leaf: NOADDR, not leaf-referenced; evidence/i3/pk).
- Callee (evidence/i3/callee.tsv): absolute SELF x2 + 0x00643E09 NO_SELF in self_symbols but its Leaf line is the bound spelling (R507-4);
  differential: each forward's one pair changes stand-in -> PDB. Table: 3 add lines (the stand-in pairs were never tabled).
- Old self spellings: reloc_bindings binds none of them; the callers already bind the PDB selves (0x0055D490, 0x004A3740, 0x0049EA10,
  0x00688360). New-spelling census: the member namers by text (0x0049EA10 0x004A3740 0x0064499C 0x0064CA15 0x00688360 0x0055D490) plus the
  callee definers; NOT the full R507-3 census of every row naming CPlayerGui (context): RQ HP14-5.
- Definer link (evidence/i3/link): HEAD 2 ?Run@T@@QAEXXZ duplicates, new 0, added 0; control +1 exactly as stated.
- Tracker (evidence/i3/tracker, CATALOG lines applied, REPO_STABLE): 4 SPLIT_CLOSED -> agree_pdb, 0 NEW_SPLIT (0x006441BE / 0x0064E019 gain
  a binder, stay agree_pdb). CATALOG.tsv: 6 lines. No T3 line names the four.
- The other 7 (evidence/ITEM3_SUBSHAPES.tsv): 0x00437660 / 0x00437D00 need only a CPlayerGui self declaration (extend HP13_DECLS, RHP7-6);
  0x00437A00 / 0x00437800 need a drawer declaration; 0x00437930 needs a CDrawStatUpdates header; 0x004379B0 / 0x00437A10 need both.

## Item 4 (CCombatSequenceDef debt rows): not attempted (context); HP13's DEBT lines carried (DEBT.tsv).

## Totals (expected tracker moves): item 1 +5 agree_pdb (4 selves + 0x00724010), item 3 +4 (splits closed); 0 NEW_SPLIT in either run.
- RQ HP14-5 recorded in RULINGS_NEEDED.
- Repo scan at hand-back lists README.md, rebuild/manifest, build_candidates.ps1, auto-re-candidates.tsv, datum_witnesses.tsv: the coordinator's landings (my tracker runs read the repo only and saw it stable: REPO_STABLE). No oracle file or object outside work/.
