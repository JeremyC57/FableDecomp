# E4_GUIDEF_1: land: 14 rows read the player GUI definition by its original name (E4_GUIDEF_1)

Built at BASE with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** `CPlayerGui` keeps its definition in a private static, `PGuiDef` (0x013B878C, both PDBs). Seven rows called it `g_PlayerGuiDef` with a made-up pointer type, the shared header declared it public, and the seven rows called `CDefinitionManager::GetDef<CPlayerGuiDef>` (0x0043FF30) by a wrong signature.

**Change.** 14 rows:
- 7 member functions use the variable, `PeekGuiDef` and `GetDef<CPlayerGuiDef>` by their PDB names; the definition's members get their Ego_r.pdb names too. 0x00438770 0x00438990 0x00438A20 use the shared `CPlayerGui.h`. 0x004387F0 0x00438AA0 0x0043A080 0x0043A380 keep their own view of `CPlayerGui` and take the definition classes from the shared headers.
- the exit destructor 0x01228B70 defines the variable through the shared header; the initializer 0x0121A360 is a thin row that includes the exit destructor's text.
- 5 rows keep their text; the variable becomes private through the shared header.

## Per line
| row | name at HEAD | now | Fable.exe |
|---|---|---|---|
| 0x01228B70 | `public: static CDefPointer<CPlayerGuiDef> CPlayerGui::PGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x00438570 | `public: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x00438770 | `CPlayerGuiDefPointer g_PlayerGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x00438770 | `public: bool CDefinitionManager::GetDef(CCharString const &, CPlayerGuiDefPointer *)` | `public: bool CDefinitionManager::GetDef<CPlayerGuiDef>(CCharString const &, CDefPointer<CPlayerGuiDef const> *) const` | 0x0043FF30 |
| 0x004387F0 | `CPlayerGuiDefPointer g_PlayerGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x004387F0 | `public: bool CDefinitionManager::GetDef(CCharString const &, CPlayerGuiDefPointer *)` | `public: bool CDefinitionManager::GetDef<CPlayerGuiDef>(CCharString const &, CDefPointer<CPlayerGuiDef const> *) const` | 0x0043FF30 |
| 0x00438990 | `CPlayerGuiDefPointer g_PlayerGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x00438990 | `public: bool CDefinitionManager::GetDef(CCharString const &, CPlayerGuiDefPointer *)` | `public: bool CDefinitionManager::GetDef<CPlayerGuiDef>(CCharString const &, CDefPointer<CPlayerGuiDef const> *) const` | 0x0043FF30 |
| 0x00438A20 | `CPlayerGuiDefPointer g_PlayerGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x00438A20 | `public: bool CDefinitionManager::GetDef(CCharString const &, CPlayerGuiDefPointer *)` | `public: bool CDefinitionManager::GetDef<CPlayerGuiDef>(CCharString const &, CDefPointer<CPlayerGuiDef const> *) const` | 0x0043FF30 |
| 0x00438AA0 | `CPlayerGuiDefPointer g_PlayerGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x00438AA0 | `public: bool CDefinitionManager::GetDef(CCharString const &, CPlayerGuiDefPointer *)` | `public: bool CDefinitionManager::GetDef<CPlayerGuiDef>(CCharString const &, CDefPointer<CPlayerGuiDef const> *) const` | 0x0043FF30 |
| 0x0043A080 | `CPlayerGuiDefPointer g_PlayerGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x0043A080 | `public: bool CDefinitionManager::GetDef(CCharString const &, CPlayerGuiDefPointer *)` | `public: bool CDefinitionManager::GetDef<CPlayerGuiDef>(CCharString const &, CDefPointer<CPlayerGuiDef const> *) const` | 0x0043FF30 |
| 0x0043A380 | `CPlayerGuiDefPointer g_PlayerGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x0043A380 | `public: bool CDefinitionManager::GetDef(CCharString const &, CPlayerGuiDefPointer *)` | `public: bool CDefinitionManager::GetDef<CPlayerGuiDef>(CCharString const &, CDefPointer<CPlayerGuiDef const> *) const` | 0x0043FF30 |
| 0x0043A570 | `public: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x00439070 | `public: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |
| 0x0043B570 | `public: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | `private: static CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 0x013B878C |

## Per address: which rows still have another name after this kit?
Read from the object symbols of all landed rows, for every other spelling in the tables. "C" = claimed by or planned by C.

| address | name | rows that still have another name |
|---|---|---|

The other addresses of the table have no other name left.

**Shared header.** `CPlayerGui.h` declares `PGuiDef` at two places (two views of the class); both are private now. No row outside this kit binds the public spelling.

## Landing
- Queue subject: `land: 14 rows read the player GUI definition by its original name (E4_GUIDEF_1)`
- Body: `CPlayerGui::PGuiDef is private as in the PDBs, and GetDef has its real signature. No function byte changes.`
