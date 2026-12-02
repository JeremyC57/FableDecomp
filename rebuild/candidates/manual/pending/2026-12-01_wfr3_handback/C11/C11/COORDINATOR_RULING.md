# Coordinator rulings (2026-12-02): C11

- **C11-R2: hold 0x005580B0.**
  - A cast that bridges row-local long stand-ins to EGameAction is stand-in debt (NF105, T3 nf312 line 1297), not a rename.
  - engine/NUISystem_CKeyRedefiner.h and engine/CActionInputControl.h exist. The row waits for a header-lane port that declares ClearDuplicateDefinitions / Redefine / UpdateKeyText and types Definition.
  - Pulled from the batch at landing, following the porter's recipe.
- **C11-R1: yes, identity research.**
  - 0x00C3D970 (body is the Coda CCoda3DSource ctor, self ??0C3DAnimationUtil) and 0x00C3F760 (self ??0CAIStateGroupBase, already tabled at 0x008FD255) leave the closure pools for identity research.
  - Their binders u13 / u22 stay held until the selves are fixed.
