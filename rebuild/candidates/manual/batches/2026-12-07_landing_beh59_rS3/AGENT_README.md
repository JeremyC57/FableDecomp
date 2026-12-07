# BEH59 run rS3 (land_scripted): the Cover slot-2 row onto its header's VIRTUAL_MODEL, and the UseCoverBase dtor's access (unblocks nS3's three Cover Allocs)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x00970610 | ?OnActivate@CAIStateGroupCreatureUseCoverBaseMethods@@QAEXXZ | ?OnActivate@CAIStateGroup_CreatureUseCoverBase@@MAEXXZ | 4 vftable dwords (UseCoverBase 0x0128D31C, AdvanceInCover, TakeCover, FindCover slot 2) |
| 0x00902F71 | ??1CAIStateGroup_CreatureUseCoverBase@@UAE@XZ | ??1CAIStateGroup_CreatureUseCoverBase@@MAE@XZ (protected) | 4 calls from the ??_G bodies 0x00902F9D / 0x009031FA / 0x009033C8 / 0x00903408 |
- 0x00970610: the UseShield recipe (rS2): the row-local flat base and _Methods stand-in go; FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL over
  ENEMYCREATUREBASE_VIRTUAL_MODEL and the polymorphic retail base (GetWorld: GOTOBED_WORLD); the row-local CCharString twin becomes the shared one (FABLE_RETAIL_CCHARSTRING,
  same ctor / dtor spellings 0x0099EBF0 / 0x0099EAE0). Object identical to HEAD but for the self (fdiff 0 lines).
- 0x00902F71: `protected:` on the row-local dtor (R522-7 access only), so the nS3 Allocs' ??_G copies (which call ??1...MAE, the header's spelling) have a definer.
  Its four ??_G callers bind it through free-function stand-ins (?CAIStateGroup_Creature*_Destruct@@YIXPAX@Z): unchanged here (NAME_FIXES open line).
- Census: both old spellings only in self_symbols.tsv and the rows. TABLE_CHANGES: none. T3: no line names either row.
- The row-local view's inline getters are emitted as unreferenced pick-any COMDATs under the view's name (no address; pk NOADDR notes), exactly as HEAD emitted
  them under the _Methods name (FABLE_FORCEINLINE does not stop VC7.1 emitting them; tried, reverted).
## Gates
- vland --recheck-landed strict leaf: RELOCATION_MATCH + PASS 2 / 2; strict headers HEADER_POLICY as HEAD (one SHARED_HEADER warning fewer).
- pk_all: NEQ 0 (PK_post.tsv). vtgate2 BAD exactly as HEAD (logs/vtgate2_head*.txt): the row-local CAnimFilter* tables in 0x00970610 and 0x00902F71's row-local
  ??_7CAIStateGroup_CreatureUseCoverBase (its slot 1 ??_E now MAE, a derived name).
- Tracker: 0x00970610 rtti_identified -> agree_pdb; 0x00902F71 split_unknown -> split_fixable (its free-function stand-in bindings remain).
- Witness (with nS3, logs/sim_S3): 6 / 6 RELOCATION_MATCH, 0 rows miss a pair, control 3 / 3. land_check pre no-claim PASS (stock: claim line).
