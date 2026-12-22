# GETDEF_CPLAYERDEF: 0044BA90 GetDef<CPlayerDef>(long)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0044ba90 public: bool __thiscall CDefinitionManager::GetDef<class CPlayerDef>(long, class CDefPointer<class CPlayerDef const> *) const. FableWin.pdb (one PDB, exact spelling). Callers: InitPlayerCharacter ("PLAYER_HERO"), CPlayer::PlayerInit (member PlayerDef).
## Rows to edit (3; symbols, drafts and opt-ins: rows.tsv)
- 0044ba90 (home): explicit instantiation of the shared header body (draft in src/; form of SR8 recipe 0078b230, graded); strong -> pick-any
- 00449d90: drop the local string, def and manager models with the stand-in body; shared headers and a plain CDefPointer local (draft in src/)
- 0048a210: two lines: GetDef is a const member template of CDefinitionManager, PlayerDef is CDefPointer<const CPlayerDef> (draft in src/). No body, so no copy
## Header edits
- none
## Settled, do not decide again
- The nine other GetDef(long) homes have the same body: only the def type of the caller tells them apart.
- CharacterDef is at +0x3C in engine/CPlayerDef.h under FABLE_RETAIL_PLAYER_DEF_COPY_PASS33 (read).
## Read or inferred, other groups
- Rule 3 decides the kit: the copy of 0044BA90 emitted by 00449d90 must become equal to the home (comdat_cmp).
- Both rows bind other names that differ (0048A070, 00487FB0, 00636E50: `CPlayer_Methods` selfs of those homes; the binders are right). Not in this sheet.
- Fallback for 00449d90: keep the local models, delete only the stand-in body and make GetDef const.

STATUS: READY TO TRY (compile 3 rows; 00449d90 is the open one)
