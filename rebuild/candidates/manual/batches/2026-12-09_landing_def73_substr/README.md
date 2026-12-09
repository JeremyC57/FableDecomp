# Landing def73_substr (2026-12-09, account A, agent DEF73)

One row: 0x0099EC70 `?GetSubString@CCharString@@QAEPAV1@PAV1@KK@Z` -> `?GetSubString@CCharString@@QBE?AV1@KK@Z` (Ego_r.pdb and FableWin.pdb; the
spelling the table already binds, witness 004af350), ported onto fable_string.h. No header change.
- Table: 2 deletes, both witnessed only by this row (census): the made-up `_g_emptyCharStringData` -> 0129aaf4 and
  `_g_charStringRefTrace_013bd800` -> 013bd800; the row now binds `?NullChar@CCharString@@1DB` / `?NoStrings@CCharString@@1JA`.
- Tracker: split_fixable -> agree_pdb.
Inferred: the statement shape (default-construct, SetString, return) and the parameter names.
