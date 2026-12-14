# Pass 33 rows, kit g50: 0x00A10390 WordWrap_FindNextLineW with the landed spelling of 0x00A10350 (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 5635ac8a16. Gated by `land_check.sh` on a clean worktree at that HEAD (log
`logs/land_check.log`). It is a row kit with no rename kit before it: only the row side changes. No script from the Codex package was run.

## Why it was held
RECONCILE: "tracker: 0x00A10350 agree_unverified -> split_unknown". The Codex row defined its file-local backward scan as
`static FindNonWhiteSpaceBackward`. Its object bound 0x00A10350 as `?FindNonWhiteSpaceBackward@@YIPBGPBG0@Z`, a second spelling next
to the landed `?WordWrap_FindNonWhiteSpaceBackward@@YIPBGPBG0@Z`. Neither spelling is in a PDB name set (the function is file-local
in wordwrap.obj, so it has no public), so the landed one stays (one address, one name).

## What this kit does
- New row 0x00A10390 `WordWrap_FindNextLineW`, built from the Codex text (`rows/00a10390`, read as data). The one edit: the static is
  renamed `WordWrap_FindNextLineW`'s landed callee name `WordWrap_FindNonWhiteSpaceBackward`, and it stays a same-TU static. Retail
  wordwrap.obj holds both functions. Tried first: an external declaration (the landed function, declaration only). VC7.1 /O2 then never
  finishes the TU (cl.exe hit the 150 s cc.py timeout twice, while the static form compiles in 0.5 s), so that form was dropped.
- Leaf `?WordWrap_FindNextLineW@@YIPB_WPB_WIPAPB_W@Z`, in Ego_r and FableWin (agree_pdb already, witness 0x00497A60).
- Tables: 2 relocation identity adds (0x00A10350 and 0x00A10310, their landed spellings), the self_symbols line, and the label.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1: 0x00A10390 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 4, NOADDR 0, NEQ 0 |
| vtgate2 | no vftable |
| Real VC7.1 link | the row object defines only its leaf externally (no landed definer): 0 LNK2005 |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (0x00A10390 stays agree_pdb; 0x00A10350 keeps one spelling) |
| Booking | UNMATCHED_ROWS -1, UNMATCHED_NOW -1, RESERVED marked 1 |

Last line of a passing run: `P33_G50_GATES_PASS`.

## Name note (not a blocker, not changed here)
0x00A10310's landed spelling is `?WordWrap_FindNonWhiteSpaceForward@@YIPBGPBG@Z` (registered descriptive, `unsigned short`). Ego_r and
FableWin carry `?WordWrap_FindNonWhiteSpaceForward@@YIPB_WPB_W@Z` (native `wchar_t`). By the PDB-wins rule that address wants a respell
of its own (landed self 0x00A10310, its descriptive line, and the callers that spell it: this row and the landed WordWrap rows). It is
a NAME_FIXES candidate. This kit binds the landed spelling so that the address does not gain a second one.
