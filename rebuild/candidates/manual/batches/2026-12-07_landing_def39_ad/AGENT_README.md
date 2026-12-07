# runs/ad (DEF39 scope 2): the CTCInventoryAbilities dtor 0x005F3CFE with its three member-dtor selves -- READY (`--release-t3 nf334,nf399`)

| row | old self | new self | grade |
|---|---|---|---|
| 0x00579616 (23) | `??1list_T_00579616@std@@QAE@XZ` (descriptive stand-in) | `??1?$_Rb_tree@W4EHeroAbility@@...@std@@QAE@XZ` (STLport, by template structure; the spelling the landed ~CTCInventoryExperience 0x0057846F already binds here) | strict RM PASS |
| 0x005F8FE6 (23) | `??1list_T_005f8fe6@std@@QAE@XZ` | `??1?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@...@std@@QAE@XZ` (STLport, by template structure) | strict RM PASS |
| 0x005FA0E7 (33) | `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` (made up) | `??1?$vector@U?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@...@std@@QAE@XZ` (FableWin.pdb, one PDB) | strict RM PASS |
| 0x005F3CFE (200) | `??1CTCInventoryAbilities@@UAE@XZ` (unchanged) | same; full port onto engine/CTCInventoryAbilities.h | strict headers + strict leaf RM PASS (HEAD: HEADER_POLICY) |

- The two tree destructors: the 0x005796AB / 0x00579FAA recipe (explicit instantiation on stlport/fable_map.h, clear declared only via
  FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE). Their clear() calls bind 0x00579353 / 0x005F8890 with the spellings the landed 0x005F1B10 already
  binds there (no new spelling; those two targets keep their own stand-in selves, `?OnKill@@YIXPAUAutoTinyOwnedList@@@Z`, a separate respell).
- 0x005FA0E7: explicit instantiation on stlport/fable_containers.h with FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL (the out-of-line __fastcall
  __destroy_aux 0x005F9A7D, whose self is that template spelling) and FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE (under /Os VC7.1 otherwise
  calls _Destroy out of line; retail expands it). /Os (`pop ecx` cleanup).
- 0x005F3CFE: the landed ctor 0x005F3BCF's opt-in set (LIFETIMES: ~CTCInventoryBase out of line, the tail jump), with
  FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (~map expands to the out-of-line ~_Rb_tree, as retail calls 0x00579616 / 0x005F8FE6, not the ~map thunks
  0x0057985B), NHeroInformationScreens CBase `_PASS22_DTOR` (the inline FableWin ~CBase: the 0x0123A3E0 store) and an explicit-specialization
  declaration of the Abilities ~vector (out of line at 0x005FA0E7; the vector<long> members free inline as retail). vtmi on the object
  (evidence/VTMI_005f3cfe_NEW.txt): `??_7CTCInventoryAbilities@@6BCTCInventoryBase@NInventory@@@` 86 slots OK (slot 0 `??_E`, ??_G bytes EQ),
  the CBase table 4 OK, `??_7CBase@NHeroInformationScreens@@6B@` 4 OK: GATE2 OK.
- No header change.
- **TABLE_CHANGES.tsv:** 3 deletes (the made-up `??1CAbilityComponentMap@@QAE@XZ` / `??1CSpellCategoryComponentMap@@QAE@XZ` /
  `??1CHeroAbilityDefEntryVector@@QAE@XZ`, witness 0x005F3CFE) and 2 adds (the new ~_Rb_tree<EUISpellCategory> and ~vector pairs; the
  EHeroAbility tree pair is already in the table under witness 0x0057846F).
- **T3_PULL.tsv:** nf334 0x005F3CFE (the class port is done) and nf399 0x00579616 (its line asks exactly for this: port 0x005F3CFE's caller model
  and delete the stand-in line). nf399's other line (0x00579887, the uncatalogued ~map thunk) stays.
- **relabel.tsv** (headerless): the three targets to their std:: class / `~_Rb_tree` / `~vector` (the 0x00579FAA / 0x005FA1BA label forms).
- Tests: unchanged standalone mirrors (none links the row's symbols).
- Gates: relsym 4 objects, 0 problems; pk_all no NEQ anywhere (the instantiations and the port gain NOADDR / EQ pick-any copies of STLport inline
  helpers: allocator / _STLP_alloc_proxy / _Rb_tree_base / _Vector_base dtors, _Destroy / __destroy / __destroy_aux of the vector members,
  CVectorMap / CArray dtors); ppcheck same x4; land_check pre PASS after the claim check with REL=nf334,nf399.
- **Carrier census** (gen/census.py over 204 candidate landed rows: every row naming EQUAL_RAW_ITEM_FIRST, CTCINVENTORYABILITIES_MAGIC,
  CHeroAbilityDef, CSliderAnimator or CTCInventoryExperience; the new selves of fw / ad / ie4): two carriers. 0x005F9452's object defines the
  ~_Rb_tree<EUISpellCategory> copy symeq-identical to this run's 0x005F8FE6 (EQ once named). 0x005F3BCF's object defines a different
  ~vector<pair<long, CDefPointer<const CHeroAbilityDef> > > copy (20 insns, cdecl __destroy_aux): it will read NEQ at 0x005FA0E7 (DEBT.tsv, R39-3).
  No carrier of operator==<CThing> (fw) or list<CSliderAnimator>::list (ie4).
- **EXPECTED_MOVES (trkrun):** 0x00579616 / 0x005F8FE6 split_unknown -> agree_std; 0x005FA0E7 split_unknown -> agree_pdb (FableWin spelling).
