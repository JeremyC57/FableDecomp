# 00daadd0 overlay (run 18 trial; touches A-area header: engine/CQ_NewOakValeIntroScript.h, a script header; copied from HEAD)
| header | opt-in | what | evidence |
| engine/CQ_NewOakValeIntroScript.h | FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_INIT_INLINE (add-only; default = HEAD declarations) | ctor 0x00DAAC00 + Init in class (R1/R2); used with HEAD's ALLOC_DECLS (in-class Alloc) | FableWin.pdb register_scripts.obj: ctor and Init S_FRAMEPROC `has eh | marked inline` |
