# run sbclan (agent DEF72, 2026-12-09): 0x0055E850 / 0x0055EA80 CTCHeroOnlineScoreboard logo-list rows off their row-local models (DEF71 DEBT `0055e850 0055ea80`)

One header change (add-only opt-in). No self, table, relabel, catalog, test or descriptive change. No tracker move. No T3 pull. HAND_TABLE_CHANGES is empty.
Base wt_T1B2 at 0f5fed3ff6. HEADERS/ grades through the plain overlay (no bare-name sibling include; no GRADE_OVERLAY needed).
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 0055e850 0055ea80.

| row | self (old = new) | what |
|---|---|---|
| 0x0055E850 | `?GetCachedClanLogosAsString@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ` | every row-local model replaced by shared headers; `std::list<CClanInfo>` walk, `ClanID` |
| 0x0055EA80 | `?GetCachedMemberLogosAsString@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ` | the same; `std::list<CClanMember>`, `MemberID` |

Both rows now include fable_string.h, engine/fable_script_text.h (GFIntToCharString), engine/CAFile.h, engine/CTCHeroOnlineScoreboard.h and
fable_resource_directories.h (DEF71's `FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR`: the row-local declaration of 0x0041A5B0 is gone).
Gone: the local CCharString / CWideString / CAFile / class models, the made-up `CList` / `SListNode` list (its out-of-line
`?size@?$CList@...` copy) and the made-up `?GetLength@CCharString@@QBEKXZ` copy (the header's is `...QBEJXZ`, both PDBs).

Header (HEADERS/engine/CTCHeroOnlineScoreboard.h, +7 lines inside the private part of the _MEMBERS block, nothing moved):
**new macro `FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CACHEDLOGOS`** declares `CCharString GetCachedClanLogosAsString();` and
`CCharString GetCachedMemberLogosAsString();`. ppid (logs/ppid.txt = evidence/PPID_includers.txt): the 35 landed sources / tests that
(transitively) include the header preprocess the same; positive control: both run rows DIFF.

## Evidence / inference
- Names, two sources each: Ego_r.pdb + FableWin.pdb S_PUB32 of both selves (private members, `AAE`), unchanged from HEAD.
- Undefined symbols of both objects are identical to HEAD's (llvm-nm diff): no binding changes, so no table line.
- **Inferred:** the file-name buffer is written `wchar_t file_name[262]` (the form of the landed sibling 0x0055FC90). HEAD had a made-up
  `CFindFileData { wchar16 FileName[260]; unsigned long Attributes; }`. The frame fixes 524 bytes only; neither PDB names a local type here.
- Tests unchanged (they model the old bodies / print PASS, as F-DEF70-14).

## Gates (evidence/)
- Non-strict: 2 x RELOCATION_MATCH PASS at head, new and after. Strict: head = 3 SHARED_HEADER_AVAILABLE warnings per row and no match line
  (HEADER_POLICY); new and after = 2 x RELOCATION_MATCH PASS, no warning.
- relsym 0 problems (head and after). pk (worktree; main + run): per row 4 EQ, 12 NOADDR, 0 NEQ. The gained pick-any copies are the STLport
  list iterator / begin / end / size inlines and `GetLength` (CCharString J, CBasicString<char>); none sits at a table address with other bytes.
- postsim 0 holds; purity genuine x2; passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK; witness reproduced; land_check pre PASS, rest PASS
  (after the claim check). Tracker (main): no move.

## Seen, not done
- The callee 0x0099EC70 is bound as `?GetSubString@CCharString@@QBE?AV1@KK@Z` (both PDBs) while its self line is the stand-in
  `?GetSubString@CCharString@@QAEPAV1@PAV1@KK@Z` (witness: other_spelling, split_fixable; unchanged from HEAD). FLAGS F-DEF72-1.
