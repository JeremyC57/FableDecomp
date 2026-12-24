# E2_GETSUBDEF_2: 4 GetSubDef homes on the shared template, 22 rows that hold copies of them

Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`). 26 rows, 6 headers with add-only opt-ins; no flag or test changes, 6 names change.
Built with `respell_batch.py prep / build --hand --model --headers` at 7a6fd3d1a1, on top of E2_GETSUBDEF_1; every check below ran on that commit.

## 1. What changes, and why

**Problem.** `CDefClassBase::GetSubDef<T>` is a member template: the compiler makes a pick-any copy in every object that uses it. Four more instances were landed as strong explicit specializations on local stand-in classes, and other landed rows held wrong copies of them. 0x005B1E5A was defined twice: strong in its own row, and as a pick-any copy in the object of 0x005AC10E (reported by account C). With this kit both are pick-any, with the same bytes.

**Edit, homes.** As in E2_GETSUBDEF_1: the row stands on the shared headers and is an instance of the shared body in `engine/CDefClassBase_GetSubDef.h`. A small helper in an unnamed namespace names the instance, so that the object emits it (confirmed rule 3 form, "address-of scaffolding helper"). The helper is never called.

**Home changes: 0x005130A0, 0x0059350C, 0x005BADE1, 0x005B1E5A** (templates, so no line in HOME_CHANGE.tsv is needed)

| Home | Function | Bytes |
|---|---|---|
| 0x005130A0 | `CDefClassBase::GetSubDef<CShopDef>` | as at HEAD |
| 0x0059350C | `CDefClassBase::GetSubDef<CStockItemDef>` | as at HEAD |
| 0x005BADE1 | `CDefClassBase::GetSubDef<CInventoryItemDef>` | as at HEAD |
| 0x005B1E5A | `CDefClassBase::GetSubDef<CHeroTitleDef>` | as at HEAD |

**Edit, the other rows.** They use the shared template and the opt-ins that give each copy the optimize setting Fable.exe has at its home. Most of them drop local stand-in classes for the shared headers. The own function of every row has the same bytes as at HEAD.
- 0x005AF64E: only its GetSubDef part changes, as agreed with account C.
- 0x00646DBD and 0x007744A0 keep a STRONG definition, of `GetDef<CThingObjectDef>` (home 0x0042B040) and of `GetDef<CThingBaseDef>` (home 0x0042AF3C). Its body is now the home's own. Other rows still define these two strongly; the next kit (E2_GETDEF_1) goes on with them.
- 0x005B4EBA no longer defines `IS_THING_ALIVE<const CThing*>` itself. It uses the pick-any copy of `engine/ThingAlive.h` (opt-in `FABLE_RETAIL_IS_THING_ALIVE_CONSTTHING_SPEED_OWNER`, already there): 21 bytes, equal to the home 0x00436380 in Fable.exe, which retail calls at this place (0x005B586E). The first version of this kit kept the strong definition, and the owner link (step 7b) refused it against the pick-any copy in 0x006BFFD0.
- 0x007744A0 keeps its local class CTCShop: its class table names wait for 0x007720C0 (C) and 0x007783D0 (ED1).

**Headers (add-only opt-ins).** `CDefClassBase_GetSubDef.h`: size bodies of the four instances and of CDefPointer<const CInventoryItemDef>::Release. `CHeroTitleDef.h`, `CHeroExperienceDef.h`: member layouts of Ego_r.pdb. `CTCHeroExperience.h`, `CTCBuyableHouse.h`, `CTCStockItem.h`: declarations of one landed member each. No text changes without the new macros.

## 2. Names

| Address | Old | New | Evidence |
|---|---|---|---|
| 0x013B8BC8 | `s_CachedDefIndex` (made up) | `?MostRecentDefIndexCached@CTCInventoryItem@@0JA` | Ego_d; one PDB |
| 0x013B8C14 | `s_CachedThingDef` | `?MostRecentThingDef@CTCInventoryItem@@0V?$CDefPointer@$$CBVCThingBaseDef@@@@A` | Ego_d; one PDB |
| 0x005D91F0 (call in 0x005BF654) | `GetCategoryIdentifier` | `?GetInventoryCategory@CTCInventoryItem@@QBEJXZ` | Ego_r.pdb, FableWin.pdb |
| 0x00773C00 (call in 0x00773E10) | `SetStockState(long)` | `?SetStockState@CTCShop@@QAEXW4ESTOCK_STATE@1@@Z` | Ego_r.pdb, FableWin.pdb |
| 0x009812C0 (call in 0x0094BB20) | `AIAction_SpeakAISpeechToTarget` returning long | the PDB form with EAIActionReturn / EAIActionRepeat | Ego_r.pdb, FableWin.pdb |
| 0x007F4F40 (own name) | `CTCStockItem_Methods::GetSellersBanter` | `?GetSellersBanter@CTCStockItem@@QAEKXZ` | Ego_r.pdb, FableWin.pdb |

`DESCRIPTIVE.tsv` retires the line of 0x013B8BC8. The third static, 0x013B8C18, follows in the kit E2_CACHEDDEF_1.

## 3. Copies in the 26 objects, before and now

Every landed function that stands as a copy in one of the objects, compared with its home (bytes and the names at the call places):

| Row | Right copies before | Right copies now | Wrong before | Wrong now | Wrong ones that stay |
|---|---|---|---|---|---|
| 0x005130A0 | 1 | 4 | 2 | 0 |  |
| 0x0059350C | 2 | 3 | 0 | 0 |  |
| 0x005AF64E | 6 | 7 | 16 | 16 | 0040f020 004118c0 0041c820 0041c830 004292c0 0042af3c 005b12f4 005b17c6 005b1a43 005b1a8d 005b2e8a 005b2ec4 005b3076 005b3100 005b31cf 005b322b |
| 0x005B0AAC | 10 | 13 | 6 | 3 | 0041c7a0 0041c7c0 005b322b |
| 0x005B1E5A | 2 | 3 | 0 | 0 |  |
| 0x005B4EBA | 31 | 36 | 6 | 3 | 0041c7a0 0041c7c0 00440990 |
| 0x005BADE1 | 3 | 4 | 0 | 0 |  |
| 0x005BD82E | 0 | 6 | 3 | 0 |  |
| 0x005BF654 | 3 | 6 | 0 | 0 |  |
| 0x005D9320 | 0 | 2 | 0 | 0 |  |
| 0x005D94B0 | 0 | 6 | 4 | 0 |  |
| 0x00646DBD | 1 | 6 | 1 | 0 |  |
| 0x006BFFD0 | 1 | 11 | 1 | 0 |  |
| 0x006D7960 | 1 | 7 | 0 | 0 |  |
| 0x0071CE80 | 2 | 11 | 2 | 0 |  |
| 0x00772250 | 0 | 9 | 2 | 0 |  |
| 0x00773950 | 1 | 9 | 2 | 0 |  |
| 0x00773E10 | 1 | 10 | 1 | 0 |  |
| 0x00774100 | 2 | 13 | 5 | 1 | 00485ff3 |
| 0x007744A0 | 5 | 10 | 1 | 0 |  |
| 0x007F4E80 | 0 | 3 | 0 | 0 |  |
| 0x007F4F40 | 0 | 3 | 0 | 0 |  |
| 0x007F4F80 | 0 | 3 | 1 | 0 |  |
| 0x008A1360 | 1 | 9 | 3 | 0 |  |
| 0x00927F30 | 9 | 12 | 2 | 0 |  |
| 0x0094BB20 | 2 | 11 | 1 | 0 |  |
| all | 84 | 217 | 59 | 23 | |
wrong now, not wrong at HEAD: []

The 23 that stay wrong are the same functions as at HEAD; none became wrong.

**Step 6b**: 525 pairs equal, 0 clash. 6 HEAD lines are strong definitions that stood there before.

## 4. Checks

- strict leaf + headers: 26 of 26; tests: 26 rows, 0 not PASS
- call targets: 655 references, 0 bad; class tables: the one of 0x007744A0 (`??_7CTCShop@@6B@`) is word for word HEAD's, wrong entries included (see section 1); orphans: 0
- 625 includers of 9 headers (the changed ones and the headers that read them) were recompiled by `--headers`; the 7 that differ are kit rows
- owner link (step 7b, run by the editor on the kit's objects with the gate's `lnk.py` and `lnk_gained.py`): no LNK2005 symbol or definer gained
- PKGATE PASS; pre-check PASS

## 5. Not done, not checked

- The full gate and the whole link were not run by the editor.
- The 16 wrong copies of 0x005AF64E and the others in the table stay on the open list.

## Landing
- Queue subject: `land: 4 GetSubDef homes on the shared template and 22 rows with right copies (E2_GETSUBDEF_2)`
- Body: `Name-risk work, research list RS4. Four more instances of the member template CDefClassBase::GetSubDef (CShopDef, CStockItemDef, CInventoryItemDef, CHeroTitleDef) are instances of the shared template now; 0x005B1E5A is no longer defined twice. 22 more rows hold right copies: wrong copies in the 26 objects go from 59 to 23. No own function changes its bytes. Two CTCInventoryItem statics take their Ego_d names, three calls and one own name their PDB names. Six headers get add-only opt-ins. Built at 7a6fd3d1a1.`
