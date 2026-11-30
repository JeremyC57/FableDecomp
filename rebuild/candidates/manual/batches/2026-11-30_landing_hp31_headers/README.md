# HP31 headers (2026-11-30): six add-only opt-ins, landed before HP31's units

| Header | Opt-in | Declares |
|---|---|---|
| `engine/CTCDoor.h` | `FABLE_RETAIL_CTCDOOR_HP31_DECLS` | OnSerialise, OnCreate |
| `engine/CTCStockItem.h` | `FABLE_RETAIL_CTCSTOCKITEM_HP31_DECLS` | OnCreate, OnInitialActivate, GetShopTC const, protected OnSerialise; `class CTCShop;` |
| `engine/CMap.h` | `FABLE_RETAIL_CMAP_HP31_DECLS` | DrawGetHeightMapSizeX / Y |
| `engine/NUISystem_CMenuEntry.h` | `FABLE_RETAIL_CMENUENTRY_HP31_DECLS` | OnLeftClicked, OnRightUnclicked |
| `engine/NUISystem_CFrontEndButton.h` | `FABLE_RETAIL_CFRONTENDBUTTON_HP31_DECLS` | protected OnRightUnclicked |
| `engine/CTCGuard.h` | `FABLE_RETAIL_CTCGUARD_HP31_DECLS` | HasFrameUpdate const |

- **Add-only.** The only removed lines are the two size asserts, pinned to their HEAD lines: `FABLE_STATIC_ASSERT_AT(90, ...)` in
  CMenuEntry.h and `_AT(34, ...)` in CFrontEndButton.h.
- **HP31's proof:** equiv over the 152-row includer closure, 0 differ. A token planted in all six headers flagged 152 of 152.
- **The coordinator's proof:** one landed includer per header, compiled before and after, then objeq:
  - 0x00931390 (CTCDoor.h), 0x00772BB0 (CTCStockItem.h, names CTCShop), 0x00642AA0 (CMap.h), 0x0056AD40 (CMenuEntry.h) and 0x0054E1B0
    (CFrontEndButton.h): SYMS_EQUAL / SECTIONS_EQUAL.
  - 0x00839940 (CTCGuard.h): the only difference is its anonymous-namespace hash, `?hit_pos` / `?hit_dir@?A0x3e45f567` ->
    `?A0x886a974d`. The hash comes from the source path (GOTCHAS: `?A0x` hashes the path, and the two compiles used different work dirs). With the hash masked, symbols and sections are equal (0 diff lines).
    No table or oracle line names either hash, the tracker merges `?A0x` hashes, and neither hash is retail's.
