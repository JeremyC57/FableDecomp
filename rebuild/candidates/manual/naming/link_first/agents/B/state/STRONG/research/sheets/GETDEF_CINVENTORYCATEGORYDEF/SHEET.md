# GETDEF_CINVENTORYCATEGORYDEF: 005C0C99 GetDef<CInventoryCategoryDef>(long), with the CCategory constructor 005BFCD9 and AddCategory 005C024A
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 005c0c99 public: bool __thiscall CDefinitionManager::GetDef<class CInventoryCategoryDef>(long, class CDefPointer<class CInventoryCategoryDef const> *) const. FableWin.pdb (one PDB, exact spelling); bound by landed 005c0121.
- 005bfcd9 public: __thiscall NInventory::CCategory::CCategory(class CDefPointer<class CInventoryCategoryDef const>, class NInventory::CTCInventoryBase *, long). Bound under this name by landed 005c0121; a name of no list, taken along because 005c024a binds it by a third spelling.
## Rows to edit (4; symbols, drafts and opt-ins: rows.tsv)
- 005c0c99 (home): explicit instantiation of the shared header body (draft in src/; form of landed 00451354 with the GLOBAL_BODY opt-in); strong -> pick-any
- 005bfcd9 (home): type names only (draft in src/)
- 005c0121: its own GetDef body differs from the home (MEASURED: 105 bytes, retail 98): add the REREAD define and write the body as the shared header does (draft in src/)
- 005c024a: class NInventory::CTCInventoryBase, CDefPointer as a template, GetDef on CDefinitionManager (draft in src/, made on B4's text for CATEGORY, not on HEAD)
## Header edits
- none
## Settled, do not decide again
- Order: after CATEGORY (builder B4, 005C2D32 + 005C024A).
- AddCategory: Ego_r and FableWin agree (IAE); landed 00621A20 binds that name.
## Read or inferred, other groups
- Rule 3 decides the kit: the copy of 005C0C99 emitted by 005c0121 must become equal to the home (comdat_cmp).

STATUS: WAITS (for B4's kit CATEGORY with 005c024a; then READY TO TRY, compile 4 rows)
