# runs/mt (DEF38 scope 4): the four CTCInventoryExperience map constructor chains respelt (12 rows) -- READY

The CTCInventoryExperience ctor 0x0057832D builds four maps through constructors whose selves were stand-ins. Each chain is map() ->
_Rb_tree(const less&, const allocator&) -> _Rb_tree_base(const allocator&), the R35-3 / DEF36 rt pattern (precedent the EHeroAbility /
CComponent* chain 0x00579842 / 0x005795EC / 0x0057937C): each row is an explicit instantiation on stlport/fable_map.h (no header change).

| member (Ego_r.pdb type; retail offset) | map | _Rb_tree | _Rb_tree_base | node |
|---|---|---|---|---|
| TutorialSoundHandles map<CCharString, unsigned long> (+0x134) | 0x00579B0A | 0x00579599 | 0x0057932F | 24 |
| UndoableStatBuys map<EHeroTrainableStatType, SExpSpendUndo> (+0x140) | 0x0057A0E8 | 0x0057962D | 0x005793A0 | 72 |
| UndoableAbilityBuys map<EHeroAbility, SExpSpendUndo> (+0x14C) | 0x0057A106 | 0x00579657 | 0x005793C4 | 72 |
| UpgradableStats map<EHeroTrainableStatType, NUISystem::CComponent*> (+0x224) | 0x0057986E | 0x00579681 | 0x00579411 | 24 |

- **Identity:** the ctor's call order (`lea ecx,[esi+134h/140h/14Ch/224h] ; call`) ties each map ctor to its member; each map ctor calls its
  tree ctor, each tree ctor its base; the header-node sizes (`push 18h` / `push 48h` malloc) fit the value types (SExpSpendUndo 52 bytes
  STLport: four list<long> + nine longs, engine/CTCInventoryExperience.h's FABLE_RETAIL_SEXPSPENDUNDO_ONLY model, the NF58 rows' recipe).
  The four map() spellings are in FableWin.pdb (one PDB, as 0x00579842's); the tree / tree-base spellings follow by template structure
  (R35-3: the PDBs are Dinkumware builds). No DESCRIPTIVE line (std:: spellings).
- **Grades:** all 12 strict headers + strict leaf MATCH / RELOCATION_MATCH PASS (evidence/grade_new_st.txt); HEAD's stand-ins graded too.
- **relabel.tsv** (headerless, 12 lines, DEF36 rt's format): the catalog names become the STL class / member names. Apply after pre.
- **TABLE_CHANGES.tsv:** deletes the five made-up lines witnessed by this run's own rows (`?ListNode_AllocateNode_<tree>@@YGXK@Z` x4,
  `?InitContainerSlot@CDisplayManager@@QAEPAVCTexture@@PAD0@Z`); no add (each call now binds the callee's new self).
- **Gates:** relsym 12 objects, 0 problems; pk_all: every copy EQ or NOADDR (the gained copies are the STLport inline members the stand-ins
  did not have; none NEQ, the reachable ones EQ: e.g. 0x00579599's base ctor call is EQ 0x0057932F); ppcheck same x12.
- **EXPECTED_MOVES:** the eight tree / base ctors to agree_std; the four map ctors split_unknown -> split_fixable (0x0057832D still binds the
  made-up member-type ctors `??0CTutorialSoundMap@@QAE@XZ` etc. until runs/ie2 lands: land ie2 right after this run).
- Tests unchanged (HEAD's). The list ctor 0x005792BF is HELD (HELD.tsv): `list<CSliderAnimator>(const allocator&)` on the shared header
  calls _List_base out of line under /Os and schedules differently under /O2.
- **Census / DEBT.tsv (R38-4):** gen/census.py compiled the 116 landed rows whose source names these map types or the run's classes
  (evidence/CENSUS_LIST.txt) and looked for the 23 new selves of sa / sb / sm / mt: one carrier, 0x009F0320 CCodeSectionManager's ctor,
  emits /O2 pick-any copies of `map<CCharString, unsigned long>()` (54 B v retail 25) and its `_Rb_tree_base` ctor (27 B v 22), neither
  referenced by nor reachable from its leaf. They read NEQ at 0x00579B0A / 0x0057932F once this run's spellings land (NOADDR before).
  Listed as debt; the row's own source is unchanged.
- The four map rows' comments were changed after the first grade (FableWin.pdb cites); the strict grade was rerun on the final text
  (evidence/grade_new_st.txt: 12 PASS).
