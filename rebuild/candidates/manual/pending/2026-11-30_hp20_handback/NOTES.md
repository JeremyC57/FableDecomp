# HP20 (2026-11-30) notes

## Setup
- Tools copied from HP19's hand-back tools/ (every agentHP19 path rewritten to agentHP20). work/inc_head, work/inc_new: `cp -r` of
  rebuild/include (diff -rq equal at copy time, 01:25); work/root_head, root_new by tools/mkroot.sh (`ln -sfn` only). The new side
  compiles through root_new; FABLE_HDR_OVERLAY is unset on every compile (HEAD side included).
- Repo scan after the roots (`find -newer BRIEF.md`): only the coordinator's files (README.md, CLAUDE.md, naming_status.py and its
  __pycache__ at 01:20:36, before my first tool run at 01:22:26; descriptive_names.tsv, COVERAGE.md, landed_metrics.json). Nothing of mine.
- Coordinator message (naming_status.py 9da8a71898, pdb_sets / ONE_PDB.tsv; 23 one-set descriptive lines removed): my HEAD tracker
  baseline work/trk/base0 started at 01:22:26, after both changes; its status/ has ONE_PDB.tsv and reads agree_pdb 31,932. No tracker
  pair was taken before the change. base0 is used only for self_leaf lookups (R507-4); every later pair is run both sides back to back
  with the REPO_STABLE check.

## Item 1 (DRAWERS.tsv, a table only)
- Census (no lock): every landed row whose text names one of the 11 drawers (317 rows; work/drawer_rows.tsv, tools/drawers.py) compiled
  at HEAD with its catalog flags (work/cen_dr, 316 objects + 0 failures; tools/census_dr.sh), plus 35 stand-in rows of the destructor
  family that do not name the class (DeleteData `@OnDie@4` / `struct T` rows, ??_G stand-ins, ??1 stand-ins, Reset rows; work/cen_dd).
- Symbol tables first (tools/symscan.py, work/symscan.tsv): only these objects define a drawer ??1 / ??_G / DeleteData copy:
  0x0043B570 (all 11), the agree_pdb ??1 rows 0x00441870 0x00441C20 0x00443D70 0x00444ED0 0x004420D0 0x00442190 0x00441800 (own
  ??1, some their ??_G), 0x00443AA0 (Melee DeleteData + ??_G) and 0x00444050 (Health Reset: DeleteData). pk_all `--leaf=<rec self>`
  `--addrs=work/addrs_dr.tsv` on all of them (work/pk_head/, every `# leaf` line names the rec self: leafcheck.txt).
- Results (HEAD): 0x0043B570's 11 DeleteData copies EQ 23 (reach y), ??1 copies 5 B NEQ (reach n), ??_G EQ 30. On HP19's try 1
  (retail CDrawBase branch; rebuilt here from HP19's rows/i3/0043b570.cpp as work/obj_i1/0043b570_try1.obj): DeleteData NEQ 63 v 23
  reach y for all 11, ??1 NEQ 51, ??_G NEQ 71 v 30 (reach n), DSU all EQ: HP19's list reproduces exactly. Other emitters: 0x00442190
  (local retail-shaped CDrawBase) DeleteData<STC> EQ 23 and ??_G EQ 30; 0x00443AA0 EQ; **0x00444050 (Health Reset, agree_pdb)
  DeleteData<CDrawHealth> NEQ 8 v 23, leafref y** (the TU sees CDrawHealth incomplete, so the delete calls no destructor): a
  pre-existing landed R502-2 copy, outside this brief (HOLDS line).
- Control (advisor): the try-1 object without `--addrs` gives HP19's pk_new_0043b570.tsv verdicts line for line (only the source
  tags of the three DSU names differ, now that self_symbols has DSU lines); with `--addrs` only 16 NOADDR -> NEQ, no other change.
- Identities (evidence/i1/identity_callee.tsv, reloc_identity.check through tools/callee.py): every DeleteData row's retail call
  target and its ??_G row's retail call target agree: Health 0x00441800, Stamina 0x00441870, Perceivers 0x00441C20, QuickAccessIcons
  0x00441CB0, AbilityButtons 0x00441EE0, Melee 0x004420D0, STC 0x00442190, 2DText 0x00443140, MiniMap 0x00443CF0, QuestInfo
  0x00443D70, GuildSeal 0x00444ED0. The DeleteData addresses come from 0x0043B570's leaf (Reset<X> table lines, then pk a2 off each
  Reset copy), so the chain is retail code end to end; the four ??1 rows on stand-in selves (0x00441CB0, 0x00441EE0, 0x00443140,
  0x00443CF0) are the class destructors by that chain. FableWin has ??1 / ??_G for all 11 (Ego_r has none).
- **0x00443080 = ??_GCDrawSpiritTargetingCursor@NPlayerGui@@QAEPAXI@Z** (FableWin 0x01A8C720): its leaf's one call relocates to
  0x00442190 (reloc_identity: the pair `??1CDrawSpiritTargetingCursor@NPlayerGui@@QAE@XZ` -> 0x00442190; table line witnessed by
  0x00443080), and 0x00442190's Leaf is ??1CDrawSpiritTargetingCursor (both STC DeleteData 0x00443B00 and 0x00443080 call it).
- 0x00442190 is split_fixable; its rival binder is 0x00443B00 (the stand-in DeleteData row, `?Cleanup_00442190@T@@QAEXXZ`).
- Headers (HP19's "no header" claims checked): NPlayerGui_<X>.h exists for 8 (Stamina, STC, Health, GuildSeal, Melee, QAI,
  AbilityButtons, QuestInfo). engine/CDrawMiniMap.h exists but is the generated flat model (global namespace, no CDrawBase base,
  opaque pads): no real members. 2DText and Perceivers: no header. Melee's header is partial (PMeleeAbilityDef only under
  FABLE_RETAIL_DEF_CLASS_BASE, no size assert). AbilityButtons and GuildSeal headers declare `~X();`, while the retail ??1 bodies
  store no vptr (implicit): a body change for their ??1 rows. STC, Health, Melee, QAI headers do not declare the ctor 0x0043B570's
  `new` needs.
- Sort (blocker_count = hard blockers + single-drawer local-model rows; the 6 multi-drawer CPlayerGui rows 0x00438230 0x00438460
  0x00439070 0x0043A080 0x0043B570 0x0043E420 are listed, not counted): **Stamina 3, SpiritTargetingCursor 4**, Health 7, 2DText 7,
  Perceivers 9, GuildSeal 9, Melee 10, MiniMap 11, QAI 16, AbilityButtons 16, QuestInfo 66. The first two with real-member
  headers: Stamina and SpiritTargetingCursor.
- Coordinator notes received: NF513 landed (a6b38197a1; rows 0x006AFDE0 / 0x008E5670 / 0x008E5FB0, no header); NF514 is the naming
  agent beside me and owns 0x004437C0 (DeleteData<CDrawStatUpdates>). My work does not change DeleteData<CDrawStatUpdates> in any
  unit row (only my scratch 0x0043B570 copies carry it, EQ 23, unchanged from HP19's try 1).
- Tracker dry run for item 2, expected before the run (both units together, catalog lines first): 0x00442980 standin -> agree_pdb,
  0x00443080 agree_unverified -> agree_pdb; 0x00441870 (agree_pdb) and 0x00442190 (split_fixable: its rival 0x00443B00 is untouched)
  no move; no side move (0x00442980's old self is shared by ~230 other addresses; 0x00443080's old self has only itself); 0 NEW_SPLIT.

## Item 2 (Stamina and SpiritTargetingCursor, the hp19_dsu_dtor form)
- **Scope as read (RULINGS_NEEDED HP20-1):** "local-model rows" = DRAWERS.tsv's single-drawer column minus 0x0043B570; "hp19_dsu_dtor's
  form" = the run-dir and port style. Order (advisor): the deciding test first (each drawer's ??1 row on its header + a scratch
  0x0043B570), then the ??_G row. The other single-drawer rows (Stamina: ClearEffects 0x0064464C, ctor 0x0064E24F; STC: ctor
  0x0064DD4D) were not attempted (context budget, and the ctor ports change a ctor self / a size-mode ctor body): DEBT lines with
  the route. The stand-in DeleteData rows 0x00443520 / 0x00443B00 (`@OnDie@4`, `struct T`) and the Reset rows 0x004440C0 /
  0x00444C20 do not model the drawer: NAME_FIXES lines, not respelled (0x004437C0's twin is NF514's).
- Locks 0x00441870 0x00442980 0x00442190 0x00443080 (HEAD rows + tests prechecked PASS before the locks: work/pre_head_i2.log).
- Rows (rows/i2/): 0x00441870 and 0x00442190 in the 0x00441B90 form (engine/NPlayerGui_CDrawBase.h + HANDLES + IMPLICIT_DTOR,
  CEnginePrimitiveHandle.h, the drawer header, CCountedPointer.h, FABLE_RETAIL_CINTELLIGENTPOINTER as at HEAD; the explicit
  CCountedPointer instantiations kept; 0x00441870's strong scaffolding deleter `DestroyDrawStamina` replaced by them, and its
  prefix Leaf `??1CDrawStamina` completed to the full self (comment only)). 0x00442980 / 0x00443080 in the 0x00442CC0 form, selves
  respelled to FableWin ??_GCDrawStamina@NPlayerGui@@QAEPAXI@Z (0x01A8BFE0) / ??_GCDrawSpiritTargetingCursor@NPlayerGui@@QAEPAXI@Z
  (0x01A8C720) (one-PDB names, owner 2026-11-30: no descriptive line). NPlayerGui_CDrawStamina.h names NParticleEngine::CParticleEmitter
  without declaring it (it has no landed includer): the two Stamina rows forward-declare it (no header edit). Prechecks PASS
  (work/pre_new_i2.log, pre_new_i2b.log); tests unchanged (flat self-contained copies, RHP11-3).
- **Header (add-only, new opt-in, RHP15-6):** engine/NPlayerGui_CDrawSpiritTargetingCursor.h gains
  FABLE_RETAIL_NPLAYERGUI_CDRAWSPIRITTARGETINGCURSOR_HP20_DECLS, the ctor declaration (both PDB sets, landed 0x0064DD4D) that
  0x0043B570's `new` needs. No unit row defines it (it is for 0x0043B570's port and the gate scratch). Its size assert moved 6 lines:
  pinned with pin_asserts.py (FABLE_STATIC_ASSERT_AT(22, ...)). Stamina's header needed no change (it declares its ctor).
- **The added gate** (scratch 0x0043B570 = HP19's try 1 with the drawer's one-line model dropped for its header; rows/i2/0043b570_{sta,stc,both}.cpp;
  pk `--leaf=??0CPlayerGui...` `--addrs`, evidence in work/pk_i2, copied to evidence/i2/pk/): **Stamina: DeleteData EQ 23 at 0x00443520
  (was NEQ 63), ??1CDrawStamina EQ 147 at 0x00441870 (reach y; address also by a2 from the DeleteData copy), ??_G EQ 30.**
  **STC: DeleteData EQ 23 at 0x00443B00, ??1 EQ 99 at 0x00442190 (reach y), ??_G EQ 30.** Both together: all six EQ, DSU EQ; the
  other nine drawers unchanged (NEQ 63, as try 1). So no body change to a shared header was needed; the stop rule did not fire.
- Unit objects (pk `--leaf=<self>`): 0 NEQ in all four; every Stamina / STC destructor-family copy EQ (??1 147 / 99, ??_G 30,
  DeleteData 23 at 0x00443520 / 0x00443B00); the rest NOADDR pick-any (std internals, CCountedPointer members, ??1CDrawBase), none
  leaf-referenced.
- objcmp2 HEAD v new (evidence/i2/objcmp_*.txt): leaf raw-equal in all four (147, 30, 99, 30). Symbol differences: the row-local
  std spellings -> the shared STLport ones (pick-any); 0x00441870 loses the strong `?DestroyDrawStamina@@YIXPAVCDrawStamina@NPlayerGui@@@Z`
  (scaffolding; no table line, no other definer) and gains the CCountedPointer<CDrawStamina> pick-any set; the ??_G rows' strong
  stand-in selves go and the pick-any PDB selves come; UND `_free` added (the inlined dealloc), UND stand-in dtor names gone.
- Grades HEAD v new (work/g_i2n STRICT=0, g_i2s strict, g_i2sl strict leaf; tools/job_i2.sh): STRICT=0 RELOCATION_MATCH PASS all 4
  both sides; **strict HEADER_POLICY -> RELOCATION_MATCH PASS for all 4** (better); strict leaf PASS (new).
- Definer link, expected before the run (R504-8; stated in tools/link_i2.sh): set = HEAD census objects of every other text namer of
  CDrawStamina / CDrawSpiritTargetingCursor (0x00438230 0x00438460 0x00439070 0x0043B570 0x0043E420 0x005CBDD2 0x00644644 0x0064464C
  0x00645821 0x0064C869 0x0064DD4D 0x0064E1E4 0x0064E24F 0x006557FB 0x00656202) + the stand-in DeleteData / Reset rows at the copies'
  addresses (0x00443520 0x00443B00 0x004440C0 0x00444C20) + the 4 unit rows HEAD v new. Expected: new = HEAD's DUP tuples, added 0
  (every symbol the rows gain is pick-any). Control (+ work/plant/dtor_plant.obj, two strong defs ??1CDrawStamina / ??1CDrawSpiritTargetingCursor):
  exactly +2. **Result: HEAD 3, new 3 (the same: ClearGui 0x0043E420 v 0x00438230, PeekGuiDef 0x0043B570 v 0x00439070, `@OnDie@4`
  0x00443B00 v 0x00443520: none involves a unit row), added 0; control +2, exactly those two.**
- `??_7` (evidence/i2/vt7.txt; RHP16-4 form): no ??_7 / ??_R / ??_E in the 8 objects (HEAD and new); the plant lists its ??_7.
- Callee (evidence/i2/callee/): differential: 0x00441870, 0x00442190, 0x00443080 pairs_same; 0x00442980 one pair respelled at the
  same target (CLandscapeBackgroundPatch_dtor_00441870 -> ??1CDrawStamina@NPlayerGui@@QAE@XZ, 0x00441870). Absolute: ??1CDrawStamina
  SELF; ??1CDrawSpiritTargetingCursor NO_SELF only for want of a self_symbols line (0x00442190's Leaf is exactly it); free / delete
  library. Hard 0.
- Table: the one line the rows witness (??1CDrawSpiritTargetingCursor -> 0x00442190, witness 0x00443080) re-derives from the new
  object. TABLE_CHANGES empty for both units; apply_table --dry: `{} misses 0`, 21 -> 21 (evidence/i2/apply_table_dry_*.txt).
  Hash-keyed lists: 0 lines. T3: no line names the 4 addresses.
- equiv_check over the STC header's includer closure (hclosure: 2 rows, 0x00439070 and 0x0064C869, + 0x00439070's test): real
  0 differing of 2; token tree (inc_new + `typedef int FableHp20PlantedToken;` after the guard) flags both rows (3 files). Every
  closure row flags; the unit rows reach the header only as new texts. 0x0043B570 does not include it at HEAD.
- Census of the new names (R508-2 / RHP14-5; no inline body in rebuild/include deletes either class with a complete type: CPlayerGui.h
  only forward-declares them): over the HEAD census of all text namers, ??_GCDrawStamina is defined by 0x0043B570 and 0x00441870,
  ??_GCDrawSpiritTargetingCursor by 0x0043B570 and 0x00442190; every copy EQ 30 at its address. RHP5-9: the selves land pick-any.
  The HEAD 0x0043B570 object keeps 5 B pick-any NEQ ??1CDrawStamina / ??1CDrawSpiritTargetingCursor copies (reach n; unchanged
  selves): RHP6-4 debt, as HP19's DSU line, gone when 0x0043B570 ports.
- Tracker dry run (work/trk/i2*, evidence/i2/trk.tsv; REPO_STABLE; catalog lines first): **0x00442980 standin -> agree_pdb, 0x00443080
  agree_unverified -> agree_pdb, as stated; 0x00441870 gains a binder only; 0 NEW_SPLIT.** agree_pdb 31,932 -> 31,934.
- Units **UNITS/hp20_stamina_dtor** (00441870 00442980) and **UNITS/hp20_stc_dtor** (00442190 00443080): rows.txt, head/payload.json
  and orig/ checked equal to HEAD (mkunit17.py), SELF_SYMBOLS, CATALOG.tsv (??_G catalog name + Module relabel, the 0x00442CC0
  form), TABLE_CHANGES header only. They do not change DeleteData<CDrawStatUpdates> (NF514's 0x004437C0).
- Tracker dry run for item 3, expected before the run: 0 moves (the leaf's 9 relocation pairs are identical HEAD v new), 0 NEW_SPLIT.

## Item 3 (0x0056FAD7 by the PASS26 LowerBound route)
- Lock 0x0056FAD7 (HEAD row + test prechecked PASS before the lock: work/pre_head_i3.log).
- **Spelling 1** (rows/i3/0056fad7.cpp; the hp19_renown_binder fix): `class CThing;` / `#define FABLE_RETAIL_STLP_BITSET_TEST_DECL` /
  `#include "engine/CVectorMap.h"` moved above the row's `#pragma optimize("y", off)` / `("s", on)`, with
  `#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26` (R490-1: a landed opt-in on a header the row already includes;
  9 landed rows define it). Precheck PASS (work/pre_new_i3.log). The test is a flat self-contained copy, unchanged; no other landed
  source or test includes the row's file (R508-1).
- pk_all `--leaf=?OpenInventory@CTCInventoryExperience@@QAEXXZ` (the row's Leaf; `# leaf` names it; evidence/i3/pk_{head,new}_0056fad7.tsv):
  **the LowerBound copy NEQ (64 v 60) -> EQ (60 v 60) at 0x0040F020**, pick-any, leafref y; 0x006804C0 (the same name's second landed
  address) ADDR_CONFLICT(EQ). The only NEQ left is ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z at 0x004118C0 (12 B, pick-any, leafref n,
  reach n, identical at HEAD: RHP6-4), as 0x0057D8BE. So the stop rule did not fire (one spelling).
- objcmp (evidence/i3/objcmp_0056fad7.txt): leaf raw-equal (278 v 278); the only difference is the LowerBound body; no symbol gained or lost.
- Grades HEAD v new (work/g_i3n STRICT=0, g_i3s strict, g_i3sl strict leaf; tools/job_i3.sh): RELOCATION_MATCH PASS both (test PASS);
  strict HEADER_POLICY both with the same four lines (CTCHeroExperience, CManager, CMainGameComponent, CTCInventoryExperience;
  evidence/i3/strict/): not worse (RHP6-1, DEBT line kept as HEAD's); strict leaf PASS.
- Definer link, expected before the run (stated in tools/job_i3.sh): set = HEAD census objects (catalog flags) of the 9 landed PASS26
  definers (0x0057D8BE 0x005ACEDA 0x005CD4C4 0x005CDA50 0x00625AF0 0x00659625 0x0079F970 0x00832260 0x0093EF30) and the two LowerBound
  Leaf rows 0x0040F020 / 0x006804C0 + 0x0056FAD7 HEAD v new; expected added 0 (the copy keeps its pick-any name); control (+ a copy of
  the new object, one strong external definition ?OpenInventory@CTCInventoryExperience@@QAEXXZ) exactly +1. **Result: HEAD 0, new 0,
  added 0; control +1, that symbol.**
- `??_7`: no ??_7 / ??_R / ??_E / ??_G in either object (evidence/i3/vt7.txt); the item 2 plant shows the reader lists a ??_7.
- Callee (evidence/i3/callee_0056fad7.*): differential 9 v 9 pairs, pairs_same; absolute as HEAD (two HEAD-same targets whose landed
  selves are stand-ins: 0x005BC6ED, 0x005795C3; untouched). Hard 0.
- Table: the two lines 0x0056FAD7 witnesses (PrepareScreen 0x005BC6ED, CTutorialSoundHandleMap::clear 0x005795C3) re-derive (pairs
  same). TABLE_CHANGES empty; apply_table --dry `{} misses 0`, 21 -> 21. Hash-keyed lists: 0 lines. T3: no line names 0x0056FAD7.
- Census: no name changes (the copy keeps its PDB name; R502-2 now met on the object).
- Unit **UNITS/hp20_lowerbound_56fad7** (rows.txt 0056fad7; head/payload.json + orig/ checked equal to HEAD by mkunit17.py; TABLE_CHANGES
  header only). It closes research HOLDS line 27 (R502-2 / R506-4).
- Tracker dry run (work/trk/i3*, evidence/i3/trk.tsv; REPO_STABLE): **0 moves, 0 NEW_SPLIT**, as stated; agree_pdb 31,932 both.
- **Item 3 result: spelling 1 works; landed-ready, no header change; tracker move 0; research HOLDS line 27 closes.**

## Totals
- hp20_stamina_dtor (0x00441870, 0x00442980): 0x00442980 standin -> agree_pdb (+1); catalog relabel.
- hp20_stc_dtor (0x00442190, 0x00443080) + HEADERS/ (the STC ctor-declaration opt-in, add-only, no definer): 0x00443080
  agree_unverified -> agree_pdb (+1; HP19's side-move address is now identified and named); catalog relabel.
- hp20_lowerbound_56fad7 (0x0056FAD7): 0 moves; closes research HOLDS line 27.
- Expected agree_pdb 31,932 (HEAD now) -> 31,934; standin 8,449 -> 8,448; agree_unverified 3,728 -> 3,727; 0 NEW_SPLIT in every run.
- 0x0043B570 stays held: 9 drawers left (HOLDS.tsv), Stamina / STC copies now EQ on their headers in the scratch.
- New finding: landed agree_pdb 0x00444050 (Reset<CDrawHealth>) carries a leaf-referenced NEQ DeleteData copy (HOLDS line).
- Departures: none beyond those written. Every write went to absolute paths under my folder; no git, no rm; FABLE_HDR_OVERLAY unset
  throughout (the new side compiled through root_new, whose include is work/inc_new).

## Follow-up gates after the advisor's review
- **0x00441870 respin:** its first new object gained 9 CCountedPointer<CDrawStamina> members from the whole-class `template class` line
  that HEAD did not have and no PDB set names (R499-3b). The line is dropped (DeleteData alone instantiated, as 0x00442980); rows/i2/
  and UNITS/hp20_stamina_dtor/rows/ carry the final text. Final object: leaf raw-equal 147, pk 0 NEQ (??_G EQ 30, DeleteData EQ 23,
  ~vector<CEnginePrimitiveHandle> EQ at 0x00440C40), the only strong DEF lost is the scaffolding DestroyDrawStamina; grades
  (work/g_i2cn, g_i2cs, g_i2csl): RELOCATION_MATCH PASS both, strict HEADER_POLICY -> RELOCATION_MATCH PASS, strict leaf PASS;
  callee pairs_same; no ??_7 / ??_R / ??_E. 0x00442190 keeps HEAD's `template class` line (its HEAD object already defines those members).
- **Gained-symbol names** (evidence/i2/gained_names.tsv): every DEF the four final objects gain over HEAD is in Ego_r / FableWin or
  Ego_d's carved set, or an std internal; none in neither.
- **Definer link rerun** with the rows at the objects' other addressed copies (0x004406D0 ~vector<CIntelligentPointer<CThing>>, 0x00440C40
  ~vector<CEnginePrimitiveHandle>) and the R508-2 control row 0x0043A570 (~CPlayerGui) added, on the final objects. Expected before the
  run (tools/job_i2c.sh header): added 0; control +2. **Result (evidence/i2/link3/): HEAD 3, new 3 (the same three tuples), added 0;
  control +2, ??1CDrawStamina and ??1CDrawSpiritTargetingCursor.** The intermediate rerun (evidence/i2/link2/) read the same.
- R508-2 control: 0x0043A570 defines ??1CCountedPointer<CDrawStamina> / <CDrawSpiritTargetingCursor> but none of the drawer ??1 / ??_G /
  DeleteData names (evidence/i1/symscan_la.tsv); symscan over the 35 stand-in rows (cen_dd) finds no drawer name either.
- **Header independence (HP20-2):** 0x00442190 and 0x00443080 compiled through root_head (HEAD include, no opt-in block) give objects
  with no symbol or body difference from the root_new ones (evidence/i2/hdrindep_*.txt). So hp20_stc_dtor lands with or without
  HEADERS/.
- Hand-back hygiene: the link images (.dll) link_dups wrote under evidence/ were removed with clean.py; later link runs wrote into
  work/ and only their .txt / .log / .rsp / .map were copied. No hand-back file carries bytes (head/payload.json: source and test texts only).
- DEBT routes corrected: 0x0064464C needs an add-only ClearEffects() declaration opt-in; the two ctor rows (0x0064E24F, 0x0064DD4D)
  emit ??_7 and need a _VIRTUALS opt-in with the RHP10-7 probe gate. DRAWERS.tsv gains the CDrawBase-source column, and its
  hard_blockers column is rewritten (the first write carried one drawer's empty list into every row; the counts were right).
- HOLDS line 27 wording: the unit meets R502-2 (the copy EQ); the line's second step, re-landing the row's letter respell, is separate.
- Tracker rerun on the final objects (work/trk/i2b*, evidence/i2/trk_final.tsv; REPO_STABLE): the same 2 moves (0x00442980 standin -> agree_pdb, 0x00443080 agree_unverified -> agree_pdb), 0 NEW_SPLIT, agree_pdb 31,932 -> 31,934.
