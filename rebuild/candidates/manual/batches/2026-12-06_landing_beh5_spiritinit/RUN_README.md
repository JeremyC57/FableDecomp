# runs/spiritinit (agent BEH5, 2026-12-06): 0x008545F0 CCreatureAction_SpiritAttack::Initialise respell (NAME_FIXES_QUEUE `PRIORITY beh4`)

land_scripted run dir, 1 row, 1 unit (worktree wt_BEH5 6b5c032344; orig/ equals the repo copy). BRIEF_BEH5 scope item 2.
- **0x008545F0** `?Initialise@CCreatureAction_SpiritAttack_Methods@@UAEXXZ` -> `?Initialise@CCreatureAction_SpiritAttack@@UAEXXZ` (Ego_r.pdb +
  FableWin.pdb 0x0287A970; retail vftable 0x01275D74 slot 12 = 0x008545F0). A **port onto the header** (R522-7 port_onto_header, like ctorref):
  the row-local stand-in class `CCreatureAction_SpiritAttack_Methods` (a struct deriving from the generated pad header) is replaced by the
  real class from engine/CCreatureAction_SpiritAttack.h `_TYPED` + `_CTOR` (BEH4's ctorref opt-in, landed; it already declares
  `virtual void Initialise();` for slot 12). No header edited.
- Three stand-ins in the same body go with it (all bytes unchanged, leafcmp raw EQUAL 30/30, relocation offsets SAME):
  - `extern "C" int SpiritHelper()` (bound `_SpiritHelper` -> 0x00694D10) = the qualified base call `CCreatureActionBase::Initialise()`
    (`?Initialise@CCreatureActionBase@@UAEXXZ`, the landed PDB self of 0x00694D10; FableWin's Initialise calls it first, 0x0287A97C).
  - `extern float g_spiritMul` (bound `?g_spiritMul@@3MA` -> 0x01255318, a descriptive line) = the literal `0.7f` (`__real@3f333333`):
    0x01255318 holds 0x3F333333 in .rdata, and FableWin.pdb names the debug build's operand `__real@3fe6666660000000` (S_PUB32 0003:0xC76A0),
    which is (double)0.7f: a compiler literal, not a named object.
  - `field10` (+0x10 of the pad header) = `CCreatureActionBase::TotalTime` (Ego_r.pdb, engine/CCreatureActionBase.h `_FULL_MEMBERS`), and the
    row-local `CMainGameComponent` = engine/CMainGameComponent.h (same inline `GetConstantFPS`, `?ConstantFPS@CMainGameComponent@@1JA`).
- **Binders:** none (a virtual reached through the vftable only; no reloc_bindings line names the self). TABLE_CHANGES.tsv removes the two
  stand-in lines this row alone witnesses (`_SpiritHelper`, `?g_spiritMul@@3MA`); no line is added (the base-call pair is already bound,
  witness 0x0069F480; `?ConstantFPS@...` already bound, witness 0x008E72D0).
- **Coordinator actions beyond the lander:** drop the descriptive_names.tsv line `01255318 ?g_spiritMul@@3MA` (the address is a literal); pull
  the three T3_PORT_QUEUE lines nf319 / nf322 / nF325 (T3_PULL.tsv): they are this very port, and land_check pre stops at holds on them.
- Test unchanged (HEAD's standalone model, `BEHAVIOUR_OK`; tests/ empty). No relabel.
