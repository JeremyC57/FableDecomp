# 0x005B43A2 for C_NR402_1 (from C_NTEXT_7)

- `005b43a2.cpp`: `?AddClothingToThing@CTCInventoryClothing@@QAEXJPAVCThing@@@Z`, on the shared headers. Trial at 4c8d6bf941 with the two header texts below: 945 of 945 bytes equal to Fable.exe; no copy in the object differs from its home. A draft: not checked by a second agent.
- `CTCHeroAttachableAppearanceModifiers.h.diff`: the row needs the switch `.._REMOVEALL` (declaration of 0x00706640 with the enum). The block `.._EDIT` in the same diff belongs to other rows of C_NTEXT_7 and stays there.
- `CTCInventoryClothing.h.diff`: the switch `.._ADDCLOTHINGTOTHING`; C_NTEXT_7 needs it too, for 0x005B4EA8.
- **Test: none new.** The landed test is untouched; whether it needs an own-object test was not decided yet (`copiesonly.py`).
