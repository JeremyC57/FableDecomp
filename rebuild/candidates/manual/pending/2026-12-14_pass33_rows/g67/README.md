# Pass 33 kit g67: 0x00A10310 respelt to its PDB name `?WordWrap_FindNonWhiteSpaceForward@@YIPB_WPB_W@Z` (rename kit) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 09213a3aba. Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`).
In-place rename kit: two landed rows and one shared header change. Closes the g59 NAME_FIXES line for 0x00A10310.

## Why
Ego_r and FableWin both name 0x00A10310 `?WordWrap_FindNonWhiteSpaceForward@@YIPB_WPB_W@Z`, with native `wchar_t` (`_W`).

The landed spelling was the `unsigned short` form `...@@YIPBGPBG@Z`, with a `best-evidence:pdb-name-wchar-mangling` descriptive line that
waited on this. The sibling 0x00A10390 WordWrap_FindNextLineW already landed with `_W` (g50), through the `__wchar_t` keyword type in
`engine/WordWrapWideChar.h`. The coordinator ruled that the PDB spelling wins.

## What this kit does
- 0x00A10310: the parameter and return type become `FableWordWrapWideChar` (`__wchar_t` under VC7.1). The bytes are unchanged: it still grades MATCH.
  The `// Leaf:` carries the PDB spelling, and the test uses the same type.
- `engine/WordWrap.h`: under `FABLE_RETAIL_WORDWRAP_ENTRY_NATIVE_PASS33`, which only 0x00A10390 and its test define, it declares the native
  wide form. The `unsigned short` declaration stays for every other includer.
- 0x00A10390: its four calls pass the wide pointer (`WordWrap_FindNonWhiteSpaceForward(reinterpret_cast<const FableWordWrapWideChar*>(p))`) in place of
  converting the result. The test's stand-in definition takes the wide type.
- Table: replace `...@@YIPBGPBG@Z -> ...@@YIPB_WPB_W@Z` at 0x00A10310 (witness 0x00A10390).
- `descriptive_names.tsv`: the 0x00A10310 line is deleted (it is now a PDB name). Labels updated.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 0x00A10310 MATCH, 0x00A10390 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| Header equivalence (4b) | 2 landed includers, 1 differs: 0x00A10390, a kit row (`EQUIV.tsv`) |
| pk_all `--leaf` | EQ 4, NOADDR 0, NEQ 0 gained |
| vtgate2 | no vftable |
| Owner link (7b) | 2 new owner objects v HEAD's: 0 LNK2005 |
| Residual binders (3b) | 0 |
| Tracker | 1 move == `EXPECTED_MOVES.tsv`: 0x00A10310 agree_descriptive -> agree_pdb |

Last line of a passing run: `P33_G67_GATES_PASS`.
