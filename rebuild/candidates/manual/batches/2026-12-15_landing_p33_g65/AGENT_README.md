# Pass 33 kit g65: 0x00C383D0 CAmbientDef::ApplyTo and 0x00C2C7B0 CAmbientBankLayer::ApplyTo, best-guess names (rename kit, ahead of the 0x00C61D10 row kit g66) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 8638cc3c39. Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`).
In-place rename kit: five landed rows change (OWNERS.tsv). The two ApplyTo bodies are the Codex units
`2026-12-14_codex_pass33_return/respell/{00c383d0,00c2c7b0}`, read as data. No script from the package was run.

## Name (descriptive rule)
0x00C383D0 forwards to its parent at +4 (0x00C2C7B0), applies the inherited flag patch at +0x40 (0x00C2C670), and returns the
80-byte voice record. No PDB name set, the GameCODA SDK or the strings name it.

The landed spellings are stand-ins, and 0x00C383D0 had three of them:
- `?Add@CRegistryLayer_00c383d0@@...` (self, and the 0x00C62530 / 0x00C621B0 callers);
- `?GetSnapshot@CInputSource@@...` (the 0x00C44AB0 caller).

Best guess, in the style of the family already landed (one name per address, used everywhere):
- 0x00C383D0 `?ApplyTo@CAmbientDef@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z`
  - `libpk/CAmbientEvent.h` already declares `CAmbientDef::ApplyTo(CPKVoiceParams&, bool, bool)`.
  - `CAmbientEmitter::Definition` (+4) is a `CAmbientDef*`.
- 0x00C2C7B0 `?ApplyTo@CAmbientBankLayer@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z`
  - The same header declares it as `CAmbientDef::Parent`'s type.
  - Its self was the stand-in `?Add@CRegistryLayer_00c2c7b0@@...`.
  - Respelling it in the same family kit stops the 0x00C383D0 unit from splitting it.
- Siblings already landed with the same signature: 0x00C14A80 `PKCDeferredBank::ApplyTo` (descriptive, style) and 0x00C2C670
  `PKCFlagPatch::ApplyTo`.

Both names get a `descriptive_names.tsv` line, basis `style` (DESCRIPTIVE.tsv).

## What this kit does
- 0x00C383D0 and 0x00C2C7B0: replaced by the Codex units on `libpk/CAmbientEvent.h`.
- 0x00C62530 CAmbientTrigger::Play and 0x00C621B0 CAmbientChannel::Update: the local `CRegistryLayer_00c383d0` model becomes
  `CAmbientDef` (`Definition` at +4). The call is `Definition->ApplyTo(params, ...)`.
- 0x00C44AB0 CAmbientEmitter::Initialize:
  - the `CInputSource::GetSnapshot` model becomes `CAmbientDef::ApplyTo`;
  - it includes `libpk/CPKVoiceParams.h`;
  - its local 0x50-byte snapshot record is passed as the voice record (`reinterpret_cast<CPKVoiceParams&>`; the rest of its local model is unchanged);
  - its `// Leaf:` is now the full mangled name, as strict leaf requires.
- Tests are updated to match.
- 0x00C62530 and 0x00C621B0 grade on plain headers, as at HEAD (HDR_AS_HEAD.txt). Their local CPKVoiceParams / CSoundEventManager models
  predate the shared headers.
- Table:
  - 0x00C383D0: replace (witness 0x00C62530); delete the GetSnapshot line (witness 0x00C44AB0).
  - 0x00C2C7B0: replace (witness 0x00C383D0).
  - 0x00C14A80: replace `CRegistryParent_00c2c7b0` with its self `PKCDeferredBank::ApplyTo` (witness 0x00C2C7B0).
  - 0x00C2C670: delete the two `CItemList_*` lines; `PKCFlagPatch::ApplyTo` is already bound.
- Manifest / catalog Module / labels: `CAmbientDef::ApplyTo`, `CAmbientBankLayer::ApplyTo`.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers (HDR_AS_HEAD: 0x00C62530, 0x00C621B0) + strict leaf | 5 / 5 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 4, NOADDR 9, NEQ 0 gained |
| vtgate2 | no vftable |
| Owner link (7b) | 5 new owner objects + 2 landed definers v HEAD's: 3 LNK2005/LNK1169 lines both sides (HEAD's own `??0CPKVoiceParams` / `SetLungedThisFrame` clashes with 0x00C62530), 0 gained |
| Residual binders (3b) | 0 |
| Tracker | 4 moves == `EXPECTED_MOVES.tsv` |

Tracker moves:
- 0x00C383D0 split_unknown -> agree_descriptive.
- 0x00C2C7B0 standin -> agree_descriptive.
- 0x00C14A80 and 0x00C2C670 split_unknown -> agree_descriptive: their last stand-in caller spellings go.

Last line of a passing run: `P33_G65_GATES_PASS`.
