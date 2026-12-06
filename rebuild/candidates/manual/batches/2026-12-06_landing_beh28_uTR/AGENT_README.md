# runs/uTR (agent BEH28, 2026-12-06): 0x00411010 respelt to the member template Transfer<CCharString>, ported onto CPersistContext.h

Worktree HEAD 061edc849f. Grade: vland strict headers + strict leaf, `--recheck-landed` (`logs/vland_new.log`): RELOCATION_MATCH, test PASS (registered
PassPattern `00411010_TEST PASS`; the test now models the member template `Transfer<T>(name, value)` over `GetDefaultVal<T>()`). No WARN. No header change.

| address | old self | new self | grade |
|---|---|---|---|
| 0x00411010 | `?Transfer@CPersistContext@@QAEXPBDAAVCCharString@@@Z` (non-template; Leaf line truncated `Transfer`) | `??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z` (Ego_r 0x0040DAD0 + FableWin 0x01895D30) | RELOCATION_MATCH (EQ 76 trial) |

Source: `template void CPersistContext::Transfer<CCharString>(const char*, CCharString&);` over engine/CPersistContext.h `_NAMED_DEFAULTS` /
`_GETDEFAULTVAL_BODY`, exactly the landed CWideString twin 0x00411060 (`??$Transfer@VCWideString@@@..`). No PDB set has the non-template spelling.

Caller scan (scope 3's precondition; `logs/callsites.txt`, tools/callsites.py over the retail .text): 49 `call 0x00411010` sites in 17 functions, all
landed rows. Each row's source declares `Transfer(const char*, T&)` only as a member template (engine/CPersistContext.h, which declares no
non-template overload, or a row-local `template<class T>` model: 0x005C3A95, 0x006E0730, 0x006E2CB0, 0x00702720, 0x00729CF0); none declares a
non-template `Transfer(const char*, CCharString&)`. So every caller already binds the template spelling (the table's one line for 0x00411010 is that
spelling, witness 0x006E0730) and the respell splits no binder; no caller is ported in this run. Object scan (`logs/objscan.txt`): the 17 callers
compiled from HEAD source (vland --recheck-landed in a scratch run, RELOCATION_MATCH x17); every relocation of each object naming a CCharString
Transfer of two arguments is `??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z` (17 of 17 objects), none the non-template.

Checks: relocation symbols (`logs/relocs.txt`): CCharString default / copy ctor and dtor (selves of 0x0099E4B0 / 0x0099EC30 / 0x0099EAE0) and
`??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@ABV1@@Z` (self of 0x004109A0). pk_all 0 NEQ (PK_post.tsv); vtgate2 GATE2 OK;
land_check pre: `logs/` (no-claim copy). holds: no T3 line names the row.
Tables: none (no made-up binder line; the template pair is already in the table under witness 0x006E0730, so the NF501 pass derives no add).
EXPECTED_MOVES: 0x00411010 split_fixable -> agree_pdb.
