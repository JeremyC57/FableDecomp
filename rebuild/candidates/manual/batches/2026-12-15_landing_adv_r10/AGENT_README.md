# Advisor work kit r10: 0x00C203A0 respelt to CSoundPlayParameterOverride across its 9 users, and 0x00C44AB0 on the real CPKVoiceParams (2026-12-15)

Items 7a of the advisor run (RULINGS Q4 A4.5, and the r08 class respell r07/FINDINGS.tsv drafted). Staged and gated, nothing landed.
Gated on origin/FullDecomp e0873f527b (after r05 / r06 / t04 / t05) by `land_check.sh` (`logs/land_check.log`); the last line of a passing run is `ADV_R10_GATES_PASS`.
In-place kit: no new row, 30 owners regraded (`OWNERS.tsv`).

## The name (best guess, no PDB / RTTI name)
`??0CSoundPlayParameterOverride@@QAE@XZ` at 0x00C203A0 is in no PDB name set (Ego_r / FableWin / Ego_d: 0 hits) and libpk has no RTTI. The evidence
for it is layout and neighbourhood:
- 0x00C203A0 zeroes a dword and two words and constructs the 20-byte CSoundPlayParameters (0x00C1BD10) at +8: the exact layout of the landed
  `libpk/CSoundPlayParameterOverride.h` class (WhichParams, WhichGainSendFaders, WhichPitchSendFaders, Params; 0x1c bytes).
- Its setters follow it at once (0x00C203C0 .. ApplyTo 0x00C20580, GetGainSendFaders 0x00C27BC0), all landed as CSoundPlayParameterOverride
  members with descriptive lines.
- CPKVoiceParams holds it at +0 and constructs it there (0x00C10A30, 0x00C266E0, 0x00C44AB0).
`DESCRIPTIVE.tsv` adds the `descriptive_names.tsv` line (no PDB / RTTI name found; insufficient naming evidence; basis as above). The search behind
it is measured in `logs/NAME_SEARCH.tsv`: 0 hits for SoundPlayParameterOverride / ParameterOverride / PlayParameterOverride in the Ego_r, FableWin and
Ego_d name sets, struct_layouts_egor / fable_types.h, the GameCODA SDK tree (text and binary) and the FSE manifest. Aeon's Lua ports are not on this
machine, so they were not searched.

## What changes
- `libpk/CPKVoiceParams.h` (FIELDS_P50): the placeholder struct `CMessageListOwner_00c203a0` is gone. Both branches now declare
  `CSoundPlayParameterOverride Overrides;` at +0 from the shared header (the PASS32 branch already did; the other branch had `m_messages`, which no
  source used). The header equivalence check finds 24 includers whose preprocessed text changes; all are owners and regrade.
- 0x00C203A0: renamed with its files (`CSoundPlayParameterOverride_CSoundPlayParameterOverride_00c203a0.cpp`, the r07 draft), on the shared
  header; new test that links the row object (masks zero, the record constructed once at +8). Catalog Source / TestSource / Module, oracle name,
  manifest relabel and labels follow.
- 0x00C10A30 CPKVoiceParams::CPKVoiceParams: ported onto `libpk/CPKVoiceParams.h` (was HEADER_POLICY with a row-local CPKVoiceParams). It uses the
  header's inline constructor in the nf86 / nf88 pick-any form (a `// Fidelity: scaffolding, not retail` anonymous-namespace helper), because the
  header body is emitted pick-any by every includer: a strong definition here gave LNK2005 against 0x00C266E0, 0x00C44AB0 and three local models.
  The owner link goes from 4 HEAD LNK2005 lines on `??0CPKVoiceParams@@QAE@XZ` to 0. Its test is rewritten to `#include` the row unit (it was a
  pasted model with its own strong constructor): the member constructors run once at +0 / +0x30, the scalars are checked, the record is 0x50 bytes.
- 0x00C44AB0 (RULINGS A4.5): the row-local 0x50-byte `SInputSnapshot` and the `reinterpret_cast<CPKVoiceParams&>` are gone; it declares
  `CPKVoiceParams params;` from the shared header and calls `params.Overrides.GetGainSendFaders(0)` (0x00C27BC0's own descriptive self). Its test
  `#include`s the row unit (no pasted copy). The local CAmbientDef / CAmbientEmitter / CTarget models stay as landed.
  The earlier test timeout (r07 FINDINGS) did not reproduce: run alone, `vt.py` gives a verdict in under a second. The r07 draft test did fail to
  link (LINK_FAIL: no fixture for `CSoundPlayParameters::CSoundPlayParameters`, which the override's fixture constructor calls). With that fixture
  added it gives PASS.
- 0x00C266E0 (+ test): `FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31` added, so the shared CSoundPlayParameters is defined. The test fixture is respelt.
- 0x00C12D50, 0x00C13310: the one-line placeholder models are replaced by the shared header. Both get full `// Leaf:` lines (strict leaf). Their
  old "one address, one name" comment lines (and 0x00C10A30's) are reworded as history.
- 0x00C37840, 0x00C62530, 0x00C621B0 (+ the two tests that paste them): the 12-byte placeholder + `_unset00c[0x10]` pad become the 0x1c-byte shared
  class. Layout unchanged. These three keep their pre-existing row-local CPKVoiceParams / CSoundEventManager models (HEADER_POLICY at HEAD too:
  `HDR_AS_HEAD.txt`); porting them is the queued g65 item. 0x00C37840 gets a full `// Leaf:` line.
- Tables (`TABLE_CHANGES.tsv`, two `replace` lines that change `reloc_bindings.tsv`):
  - `??0CMessageListOwner_00c203a0@@QAE@XZ -> ??0CSoundPlayParameterOverride@@QAE@XZ` (target 0x00C203A0, witness 0x00C37840);
  - `?GetPressed@SInputSnapshot@@QAEGJ@Z -> ?GetGainSendFaders@CSoundPlayParameterOverride@@QBEGG@Z` (target 0x00C27BC0, witness 0x00C44AB0).
  Self line of 0x00C203A0 replaced.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 33 / 33 MATCH or RELOCATION_MATCH, test PASS (30 owners + 3 EH funclet includers; 3 local-model rows with plain headers as at HEAD) |
| header equivalence | 152 includers, 24 differ, all owners |
| pk_all | 0 gained NEQ |
| vtgate2 | 2 objects with a vftable, 2 OK |
| real VC7.1 link | 30 owner objects: 0 LNK2005 (HEAD's owner objects: 4 on `??0CPKVoiceParams@@QAE@XZ`); gained 0 |
| tracker | 2 moves = EXPECTED_MOVES.tsv: 0x00C203A0 standin -> agree_descriptive, 0x00C27BC0 split_unknown -> agree_descriptive |
| residual-binder census | 0 |

## Independence and order
- It does not touch `libpk/CSoundPlayParameterOverride.h` or 0x00C2E2B0. Measured with t07's two files overlaid (`logs/EQUIV_with_t07.txt`): t07's
  0x00C2E2B0 does not include `libpk/CPKVoiceParams.h` at all, and the differing includers are the same owners. So it is independent of t07 and can
  land before or after it. It touches no file of r05-r07 or t0x.
- Data note (not changed here): `self_symbols.tsv` holds stale duplicate first lines for several owners (for example 0x00C14A80 `...PKCPlaybackState...`,
  0x00C29F70, 0x00C2A390, 0x00C2C670, 0x00C377B0, 0x00C44BC0, 0x00C44D80, 0x00C61CE0). `OWNERS.tsv` takes each leaf from the source's `// Leaf:` line.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r10.
