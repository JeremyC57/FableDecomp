# runs/rt (DEF36 scope 2, ruling R35-3): the six STL tree / map constructors under CTCInventoryAbilities' typed maps, onto stlport/fable_map.h -- READY pending R36-2 (lands without 0x005F3BCF)

| row | old self (made-up) | new self | grade |
|---|---|---|---|
| 0x005F895F (22 B, /Os) | ?Allocate_24Byte_Variant3@@YIPAPAXPAPAXPAX1@Z | _Rb_tree_base<pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> >(const allocator&) | strict RM PASS |
| 0x005F8FBC (42 B, /Os) | ?Render_InitializeNode_24Byte_Var3@ListNodeOwner_005f8fbc@@QAEPAU1@KK@Z | _Rb_tree<EUISpellCategory, ...>(const less&, const allocator&) | strict RM PASS |
| 0x005F9452 (25 B, /Os frame) | ?map@map_T_005f9452@std@@QAEPAU12@XZ | ??0?$map@W4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@...@QAE@XZ (FableWin, one PDB) | strict RM PASS |
| 0x0057937C (22 B, /Os) | ?Alloc_24ByteStruct_17@@YIPAPAXPAPAXPAX1@Z | _Rb_tree_base<pair<const EHeroAbility, NUISystem::CComponent*> >(const allocator&) | strict RM PASS |
| 0x005795EC (42 B, /Os) | ?Container_InitSmall2@ListNodeOwner_005795ec@@QAEPAU1@KK@Z | _Rb_tree<EHeroAbility, ...>(const less&, const allocator&) | strict RM PASS |
| 0x00579842 (25 B, /Os frame) | ?map@map_T_00579842@std@@QAEPAU12@XZ | ??0?$map@W4EHeroAbility@@PAVCComponent@NUISystem@@...@QAE@XZ (FableWin, one PDB) | strict RM PASS |

- Identity: the two map spellings are FableWin.pdb's (one PDB each; full spellings in SELF_SYMBOLS.tsv), the constructors of Ego_r.pdb's
  CTCInventoryAbilities::CategoriesLists (map<EUISpellCategory, CComponent*>) and UnassignedIcons / AbilitiesMenuEntries
  (map<EHeroAbility, CComponent*>), which CTCInventoryAbilities::CTCInventoryAbilities 0x005F3BCF constructs at +0x194 / +0x1A0 / +0x1AC
  (calls 0x005F9452, 0x00579842 x2). Call chain (retail E8 scan, gen/callers.py, evidence/CALLERS.txt: one E8 caller each for the four tree rows and 0x005F9452; 0x00579842 has three, 0x005F3BCF x2 and 0x0057832D): map -> tree (0x005F9452 -> 0x005F8FBC, 0x00579842 ->
  0x005795EC) -> tree base (-> 0x005F895F, -> 0x0057937C, 24-byte header node = 16-byte link + 8-byte pair). The PDBs are Dinkumware builds,
  so the STLport tree / tree-base spellings follow by template structure (std:: spellings: no descriptive line, GOTCHAS beh34).
- Sources: stlport/fable_map.h (FABLE_RETAIL_STLP_MAP) explicit instantiations, the landed precedents 0x0042AC52 / 0x0042B72B / 0x0042BF35;
  key types from engine/CTCInventoryAbilities.h (FABLE_RETAIL_CTCBASE / _CTCINVENTORYBASE / _CTCINVENTORYABILITIES / _MAGIC for the nested
  enum) and engine/EHeroAbility.h. **No header change** (the R35-3 fable_map.h grant was not needed). Tests: the landed standalone tests,
  unchanged.
- Gates (evidence/): no compile warnings (strict and non-strict); relsym 0 problems (with the run's own SELF_SYMBOLS); pk_all 0 NEQ on all six
  (the map objects' tree / base copies EQ); no ??_7; ppcheck same x6. Grade WARNs: STANDIN_LEAF / RELOC_NAME only; as I read them, the descriptive
  catalog labels ("Allocate_24Byte_Variant3" ...) disagree with the STL selves; relabel.tsv carries the six catalog names (coordinator relabel, as def34).
- TABLE_CHANGES: delete the made-up base-call lines ?ListNode_AllocateNode_005f8fbc@@YGXK@Z -> 0x005F895F and ?ListNode_AllocateNode_005795ec@@YGXK@Z
  -> 0x0057937C (witnesses in the run). No add line.
- Left outside the run (witness not in it; listed in NAME_FIXES): ??0CSpellCategoryComponentMap@@QAE@XZ -> 0x005F9452 (witness 0x005F3BCF) and
  ??0CAbilityComponentMap@@QAE@XZ -> 0x00579842 (witness 0x0057832D). They go with the 0x005F3BCF port (HELD.tsv) and a later 0x0057832D port;
  until then both map addresses read split_fixable.
- Carrier census (evidence/CENSUS.txt): no landed object among 541 candidate rows defines any of the six new selves, so no pick-any copy
  starts reading against these addresses.
- R36-2: BRIEF_DEF36 put 0x005F3BCF in this run; it is not here. The coordinator decides whether rt lands alone (two map addresses move to
  split_fixable, every other move is to agree_std) or waits for the 0x005F3BCF port.
- 0x005F3BCF itself is not in this run: HELD (see HELD.tsv: two-base 303-byte constructor, needs the map / vector-fill / pair-dtor
  out-of-line opt-ins and both MI vftables gated slot by slot; not attempted within this context).
- EXPECTED_MOVES (measured with relabel.tsv applied): 0x005F895F / 0x0057937C split_unknown -> agree_std, 0x005F8FBC / 0x005795EC standin ->
  agree_std, 0x005F9452 / 0x00579842 split_unknown -> split_fixable (the two made-up binder lines above).
- land_check pre stops at the claim check (coordinator); lcrest PASS (holds, results, stale, HEAD grade + pk_head).
