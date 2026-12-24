# E2_GETSUBDEF_1: 3 GetSubDef homes on the shared template, 8 rows that hold copies of them

Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`). 11 rows, 4 headers with add-only opt-ins; no flag, test or name changes.
Built with `respell_batch.py prep / build --model --headers` at 2a02032578; every check below ran on that commit.

## 1. What changes, and why

**Problem.** `CDefClassBase::GetSubDef<T>` is a member template: the compiler makes a pick-any copy in every object that uses it. Three instances were landed as strong explicit specializations on local stand-in classes. Other landed rows held a wrong copy: a stand-in body, or the right text compiled for speed although Fable.exe has it for size.

**Edit, homes.** The three rows now stand on the shared headers and are instances of the shared body in `engine/CDefClassBase_GetSubDef.h`. A small helper in an unnamed namespace names the instance, so that the object emits it (confirmed rule 3 form, "address-of scaffolding helper"). The helper is never called.

**Home changes: 0x005DA240, 0x0074F6A0, 0x00788E53** (templates, so no line in HOME_CHANGE.tsv is needed)

| Home | Function | Bytes |
|---|---|---|
| 0x005DA240 | `CDefClassBase::GetSubDef<CExpressionSubDef>` | as at HEAD |
| 0x0074F6A0 | `CDefClassBase::GetSubDef<CContainerRewardHeroDef>` | as at HEAD |
| 0x00788E53 | `CDefClassBase::GetSubDef<CTrapDef>` | as at HEAD |

**Edit, the other 8 rows.** 0x005F4C8F, 0x0074E860, 0x00772490, 0x00772510, 0x00772590, 0x00774C60, 0x007EEFE0 and 0x0094D780 use the shared template and the opt-ins that give each copy the optimize setting Fable.exe has at its home. 0x0074E860, 0x007EEFE0 and 0x0094D780 drop local stand-in classes for the shared headers. The own function of every row is as at HEAD.

**Headers (add-only opt-ins).** `CDefClassBase_GetSubDef.h`: size body of GetSubDef<CTrapDef>. `CContainerRewardHeroDef.h`, `CTrapDef.h`: inline `StatGetTypeName`. `CTCExpression.h`: declaration of `OnCreate`. No text changes without the new macros.

## 2. Copies in the 11 objects, before and now

Every landed function that stands as a copy in one of the objects, compared with its home (bytes and the names at the call places):

| Row | Right copies before | Right copies now | Wrong before | Wrong now | Wrong ones that stay |
|---|---|---|---|---|---|
| 0x005DA240 | 0 | 3 | 2 | 0 |  |
| 0x005F4C8F | 10 | 11 | 2 | 2 | 0040f020 004118c0 |
| 0x0074E860 | 12 | 15 | 3 | 0 |  |
| 0x0074F6A0 | 1 | 4 | 2 | 0 |  |
| 0x00772490 | 1 | 6 | 3 | 0 |  |
| 0x00772510 | 1 | 6 | 3 | 0 |  |
| 0x00772590 | 1 | 6 | 3 | 0 |  |
| 0x00774C60 | 12 | 17 | 9 | 4 | 00485ff3 00777430 00777a90 00777fe0 |
| 0x00788E53 | 2 | 4 | 1 | 0 |  |
| 0x007EEFE0 | 0 | 5 | 0 | 0 |  |
| 0x0094D780 | 8 | 11 | 6 | 3 | 004d6ad8 004d9a7f 00788dbe |
| all | 48 | 88 | 34 | 9 | |
wrong now, not wrong at HEAD: []

The 9 that stay wrong are the same functions as at HEAD; none became wrong. They are not homes of this kit and stay on the open list.

**Step 6b** compared 27 pairs that this kit changes from strong to pick-any: 27 equal, 0 differ, 0 clash. Its 9 HEAD lines are strong definitions that stood there before.

## 3. Checks

- strict leaf + headers: 11 of 11; tests: 11 rows, 0 not PASS
- call targets: 182 references, 0 bad; class tables: no object of the kit has one; orphans: 0
- 429 includers of the 4 changed headers (and the headers that read them) were recompiled by `--headers`; the 5 that differ are kit rows
- PKGATE PASS; pre-check PASS

## 4. Not done, not checked

- The full gate and the whole link were not run by the editor.
- The second GetSubDef kit follows: CShopDef, CStockItemDef, CInventoryItemDef and CHeroTitleDef. It changes `CDefClassBase_GetSubDef.h` again, so it lands after this one.

## Landing
- Queue subject: `land: 3 GetSubDef homes on the shared template and 8 rows with right copies (E2_GETSUBDEF_1)`
- Body: `Name-risk work, research list RS4. Three instances of the member template CDefClassBase::GetSubDef stood as strong specializations on local stand-in classes; they are instances of the shared template now. Eight more rows hold right copies of them: 25 wrong copies in the 11 objects are gone, 9 stay as at HEAD. No own function changes its bytes, no name changes. Four headers get add-only opt-ins. Built at 2a02032578.`
