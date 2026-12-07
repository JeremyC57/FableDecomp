# runs/mp (DEF47): the map<unsigned long,long> constructor chain 0x004533C5 -> 0x004518B7 -> 0x0045106F (R45-4 step 1)

Three respells onto stlport/fable_map.h, no header change. Lands **after runs/mc** (R41-1), before runs/ct.

| row | was (made-up / placeholder) | now |
|---|---|---|
| 0x0045106F | `?ListNode_AllocateNode_Variant_H@@YIPAPAXPAPAXPAX1@Z` | `_Rb_tree_base<pair<const unsigned long,long>,allocator<..> >::_Rb_tree_base(const allocator&)` (template structure) |
| 0x004518B7 | `?ListNode_Init_H@ListNodeOwner_004518b7@@QAEPAU1@KK@Z` | `_Rb_tree<unsigned long,..>::_Rb_tree(const less&, const allocator&)` (template structure) |
| 0x004533C5 | `?map@map_T_004533c5@std@@QAEPAU12@XZ` | `??0?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@XZ` (FableWin.pdb 0x01953FFE, one PDB) |

The chain must move together: map() calls the tree constructor, which calls the base constructor; respelling one alone would bind a second
spelling at the next address. Each row is an explicit instantiation under `#pragma optimize("s", on)` (map(): the landed 0x004DF86C recipe,
FABLE_RETAIL_STLP_MAP + FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE). All three matched on the first compile.

## Tables
- TABLE_CHANGES: delete `?ListNode_AllocateNode_Variant_H@@YGXK@Z` -> 0045106f (witness 004518b7); add the two new selves as the respelt
  witnesses call them (witness derive). The four made-up binders at 0x004533C5 stay (one is deleted by runs/ct; the other three are
  NAME_FIXES: witnesses 0x00453888, 0x00454629, 0x0045C8D3; the last binds the real FableWin name of 0x00453888, R47-4).
- relabel: the three STL spellings (no header line).
- T3: nf303 line 682 (keyed 0x004533C5) holds this run. It is **re-keyed**, not retired: `T3_REKEY_old.tsv` / `T3_REKEY_new.tsv` (one pair)
  move it onto 0x00454629, the first of the three witnesses still binding a made-up spelling there.
- No descriptive line: the two tree spellings are plain std:: template structure, map() is a FableWin.pdb name.

## Gates
- Grades: all three RELOCATION_MATCH PASS non-strict and strict headers + strict leaf (evidence/GRADES.txt; STANDIN_LEAF warns until the
  relabel is applied).
- relsym 0 problems; ppcheck same.
- pk_all: every gained copy is EQ or NOADDR; with the three new selves passed as `--addrs` every tree-member copy in the three objects is EQ
  (evidence/PK_ADDRS_SIM.txt).
- R41-1 census (evidence/CENSUS_raw.txt): DEF46's 221-row map<unsigned long,long> candidate list plus 12 rows landed since, compiled with
  VC7.1: the only other definer of any of the three spellings is 0x00A96E40 (the base constructor, /O2: NEQ) -> runs/mc.
- R52-1: link.exe over mp + mc + ct objects, both orders, 0 LNK2005.
- Tracker: exactly the 3 moves in EXPECTED_MOVES.tsv (with mc; `trkrun.sh all ab mc mp ct`). 0x004533C5 goes split_fixable -> split_pdb_multi:
  the binder `??0CSpecialEffectsStringMap@@QAE@XZ` (witness 0x0045C8D3) is a FableWin.pdb name too, but of 0x00453888, the struct's wrapper
  ctor that calls map() (evidence/CALLERS.txt; R47-4, NAME_FIXES). Multi-target symbols: 1,168 before and after (no rise).
- Witness stage (gen/wit.sh, simulation copy F47-2; all six runs): every table line of the rows reproduced, 0 missing pairs (runs/WITNESS_control_all_runs.txt).
- land_check pre (stock): stops at the missing DEF47 claim line; lcrest with REL=nf303 (the line-682 pull) PASSes.

## Tests
HEAD tests kept (standalone; manifest PassPatterns LISTNODE_H_PASS / LISTNODE_INIT_FAMILY_PASS / 004533c5_TEST PASS).
