# runs/cl (DEF40 scope 1): the two tree clear() selves and their two _M_erase callees -- READY

| row | old self | new self | grade |
|---|---|---|---|
| 0x00578FA1 (45) | `?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z` (made up) | `?_M_erase@?$_Rb_tree@W4EHeroAbility@@...@std@@AAEXPAU?$_Rb_tree_node@...@2@@Z` (STLport, by template structure) | strict RM PASS |
| 0x005F80F4 (45) | same made-up spelling | `?_M_erase@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@...` | strict RM PASS |
| 0x00579353 (41) | `?OnKill@@YIXPAUAutoTinyOwnedList@@@Z` (made up) | `?clear@?$_Rb_tree@W4EHeroAbility@@...@std@@QAEXXZ` (= the landed 0x005F1B10 / 0x005EEFF2 binder) | strict RM PASS |
| 0x005F8890 (41) | same made-up spelling | `?clear@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@...@std@@QAEXXZ` (= the 0x005F1B10 binder) | strict RM PASS |

- DEF39 NAME_FIXES (the clear selves). The clear recipe (landed 0x005793E8: fable_map.h body, `FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY`)
  references `_M_erase` at 0x00578FA1 / 0x005F80F4, whose selves were the made-up `BuildTreeArray`: a table add there would give each a second
  spelling, so the run respells both (the landed 0x00578FF5 recipe: explicit instantiation of the fable_map.h member). Retail callers
  (E8 scan): 0x00578FA1 by itself and 0x00579361 only; 0x005F80F4 by itself and 0x005F889E only; 0x00579353 by 0x00579616 / 0x005EEFF2 /
  0x005F1B10; 0x005F8890 by 0x005F8FE6 / 0x005EEFF2 / 0x005F1B10.
- EUISpellCategory rows use the landed 0x005F8FE6's define / include set (CTCInventoryAbilities.h for the nested enum).
- Tests: unchanged standalone mirrors (none links the row's symbols).
- **TABLE_CHANGES.tsv:** 2 adds, the `_M_erase` pairs (witness = the clear rows; each = the target's new self). The clear pairs are already in
  the table (witness 0x005F1B10). No delete (no table line binds the old made-up spellings at these targets).
- **relabel.tsv** (headerless): the four targets to their std:: `_Rb_tree` class / `_M_erase` / `clear` (the runs/ad class strings).
- No header change. No DESCRIPTIVE_NAMES line (STLport spellings, in no PDB name set).
- Gates: relsym 4 objects, 0 problems; pk_all no NEQ (the _M_erase objects gain 2 NOADDR pick-any copies each: `_Destroy<pair>` and
  `allocator<_Rb_tree_node>::deallocate`); ppcheck same x4; land_check pre (evidence/land_check_pre.txt, _rest.txt).
- **Carrier census** (gen/census.py over 130 landed rows naming EHeroAbility / EUISpellCategory with a map / tree, or including
  CTCInventoryAbilities.h / CTCInventoryExperience.h with fable_map): three carriers, every copy symeq-EQ to the new row
  (evidence/CENSUS.txt): 0x00579842 (EHeroAbility _M_erase + clear), 0x005F9452 (EUISpellCategory _M_erase + clear), 0x005F519F (all four).
- **EXPECTED_MOVES (trkrun):** 0x00578FA1 / 0x005F80F4 standin -> agree_std; 0x00579353 / 0x005F8890 split_unknown -> agree_std.
