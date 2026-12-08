# 00da8bf0 overlay (touches A-area header: engine/CQ_MinionClifftopChaseScript.h, a script header; re-copied from HEAD in run 18)
| header | opt-in | what | evidence |
| engine/CQ_MinionClifftopChaseScript.h | FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV | hand841 class definition (Alloc/GetParentScript/Main declared) | Ego_r/FableWin names, entity vtable 0x012D75F0 |
| same | FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV_INLINE (nested, add-only) | ctor + Alloc + Main in class (R1/R2) | FableWin.pdb register_scripts.obj: Main S_FRAMEPROC `marked inline`; ctor shape = landed Alloc row 0x00DA60A0 |
