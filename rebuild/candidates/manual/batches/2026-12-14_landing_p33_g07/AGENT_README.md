# Pass 33 rows, kit g07: CScriptThing::NullString respelled to the PDB's protected form; rows 0x00E2EC30 and 0x00F1EED0 (2026-12-14)

Staged and gated; nothing landed. Base: HEAD b42f9c1fcd (g01-g04 landed; independent of g05 / g06: no shared file). Gated by
`land_check.sh` on a clean worktree at that HEAD (log `logs/land_check.log`). No script from the Codex package was run.

## Why
Rows 0x00E2EC30 and 0x00F1EED0 bind `?NullString@CScriptThing@@1VCCharString@@A`, the protected static. That is the PDB spelling:
Ego_r and FableWin PUB32 have it, and Ego_d LF_STMEMBER 0xBCD2. The landed binders spelled it public (`@2`), so each row moved
0x0143E8EC to split_fixable and was held. Codex's 22 one-row respells of those binders were each refused for the same split (naming
g27, `naming/NOT_APPLIED.tsv`). Under the naming rule (PDB spelling wins), this kit does them as one unit:
- **Table:** `replace` `@2 -> @1` at 0x0143E8EC (witness 0x00E39140, the definition's row).
- **All 22 landed binders, respelled.** None of their objects references `@2` afterwards (llvm-objdump). The form per binder
  (`OWNERS.tsv`; the HEAD text is in `logs/owner_was/`):
  - **`#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32` only** (the header's existing protected spelling): 0x004AA8B0,
    0x004AA8D0, 0x004AA900, 0x004AA9E0, 0x00D75060, 0x00DF6010, 0x00E2B090, 0x00E5E5A0, 0x00E5EBD0, 0x00E6A0B0.
  - **Codex's respell source and test** (`respell/<addr>/`, read as files): 0x008D0C50, 0x008D0E00, 0x00D73C70, 0x00DA8970,
    0x00E2E520, 0x00E39140, 0x00E9CB20, 0x00EDBD80, 0x00F08590. These rows had local `CScriptThing` models (HEADER_POLICY under strict
    at HEAD); Codex's text moves them onto the shared headers, and they now pass strict.
  - **Codex's respell source with the HEAD test:** 0x004AAA10 (Codex's test fails).
  - **0x00D71B30:** its HEAD local model gets `protected:` around the static. Codex's text declares four vftables that retail has no
    RTTI for, so vtgate2 gives new BAD lines. The row stays HEADER_POLICY under strict, as at HEAD (`HDR_AS_HEAD.txt`: plain headers +
    strict leaf).
  - **0x00EEC410:** the define, plus a derived-scope accessor `CScriptThingNullStringAccess::Get()`, marked `Fidelity: scaffolding,
    not retail`. Its row-local `DefNameOf` (retail inlines the member `CScriptThing::GetDefName`) reads the static from a free
    function, which the protected spelling refuses. The accessor is inlined and never instantiated: RELOCATION_MATCH, and the same
    vtgate2 verdict as HEAD. Codex's text added two RTTI-less vftables, so it was not used.

## Rows
| Row | Catalog name | Leaf | Codex source | Bucket / extent | Grade (strict) | Flags |
|---|---|---|---|---|---|---|
| 0x00E2EC30 | `NScript::CV_AmbushScamScript::GetTrickster` | `?GetTrickster@CV_AmbushScamScript@NScript@@QAE?AVCScriptThing@@XZ` | `rows/00e2ec30/00e2ec30.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00F1EED0 | `NScript::CQ_ArenaScript::PlayWave` | `?PlayWave@CQ_ArenaScript@NScript@@QAEXXZ` | `rows/00f1eed0/00f1eed0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |

## Gates (`land_check.sh`, the g05 form plus two owner rules; `logs/`)
| Gate | Result |
|---|---|
| Grade + test | 24 / 24 (2 rows + 22 binders) MATCH or RELOCATION_MATCH, test PASS; strict headers + strict leaf, 0x00D71B30 plain headers + strict leaf as at HEAD |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 209, NOADDR 303, **0 gained NEQ**. The 13 NEQ lines in 5 binder objects (0x00DF6010, 0x00E2B090, 0x00E5E5A0, 0x00E5EBD0, 0x00E6A0B0) are the same in their HEAD objects (`logs/pk/pkhead_*.tsv`); this is HEAD's debt, not gained |
| vtgate2 | 17 objects: 12 GATE2 OK. 5 binders (0x00D71B30, 0x00DF6010, 0x00E2B090, 0x00E5EBD0, 0x00EEC410) have exactly their HEAD objects' verdict, line for line (`logs/vthead_*.txt`) |
| Real VC7.1 link, rows | 2 row objects + 55 definers v the definers alone: 7 v 7 lines, **0 new LNK2005 symbols** |
| Real VC7.1 link, binders | 22 new objects + 48 definers v HEAD's 22 objects + the same definers: 10 v 11 lines, **0 gained** |
| Tracker | 1 move == `EXPECTED_MOVES.tsv`: **0x0143E8EC agree_unverified -> agree_pdb**. The rows were agree_* through the manifest already. No address gains a spelling |
| Table | 1 replace + 2 adds, 0 misses; multi-target 20 -> 20 |
| Booking | UNMATCHED_ROWS -2, UNMATCHED_NOW -2, RESERVED marked 2 |

Last line of a passing run: `P33_G07_GATES_PASS`.
