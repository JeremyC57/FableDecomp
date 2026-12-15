# Naming kit n10: 0x006D7550 is CTCHeroExperience::SetAsBlocked, not a second AddSuccessfulBlockParry (step 1, DUPLICATE_SELF)

Staged and gated; nothing landed. The t03 audit's DUPLICATE_SELF line: two landed rows, 0x006D7490 and 0x006D7550, both defined
`?AddSuccessfulBlockParry@CTCHeroExperience@@QAEXXZ`. Retail has no ICF (GOTCHAS 458), so one of them is misnamed. Codex Q5 left it open
because the two 27-byte bodies are identical. This kit decides it from neighbour order and callers, not from the bodies.

## Evidence (three sources)
- **Ego_r order:** GetNextExperienceFallbackMultiplier 0x00588A00, **AddSuccessfulBlockParry 0x00588A50**, GetNextFlourishLevel 0x00588A70,
  (CAttackHistoryCombo::IsComboSuccess), GetAttackVariationMultiplier 0x00588BA0, **SetAsBlocked 0x00588C00**, OnRegionLoad 0x00588C20.
  Both slots are 0x20 bytes.
- **FableWin order:** AddSuccessfulBlockParry 0x01EF2BF0, GetNextFlourishLevel 0x01EF2C40 ... SetAsBlocked 0x01EF3C20 ... OnRegionLoad 0x01EF6A70.
- **Retail:** 0x006D7490 is followed by GetNextFlourishLevel 0x006D74B0 (landed self), and 0x006D7550 by OnRegionLoad 0x006D7570 (landed
  self). So 0x006D7490 is AddSuccessfulBlockParry and 0x006D7550 is SetAsBlocked (`QAEXXZ`, same signature).
- **Callers agree.** CTCCombat::SetStruck 0x00734C60 calls 0x006D7490 when `BlockingNumFrames <= 6` (a parry). CThingGameObject::OnHit
  0x00839940 calls 0x006D7550 under `if (hit_params.IsBlocked())`.

## Change
- **0x006D7550 self:** respelt to `?SetAsBlocked@CTCHeroExperience@@QAEXXZ`. The file is renamed to `CTCHeroExperience_SetAsBlocked_006d7550.cpp`
  with its test, through `CATALOG_EDITS.tsv` (Source / TestSource) and FILES `delete` + add. The row gains a full `// Leaf:` line.
  Also: catalog oracle name (`ORACLE_EDITS.tsv`), manifest label (`MANIFEST_RELABEL.tsv`), labels line, `SELF_SYMBOLS.tsv`, `RENAMED.tsv`.
- **0x00839940 binder:** calls `SetAsBlocked()`, declared in `engine/CTCHeroExperience.h` under a new nested opt-in
  FABLE_RETAIL_CTCHEROEXPERIENCE_SETASBLOCKED (inside FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) that only this row defines, so the 101 other
  includers preprocess to the same text (step 4b).
- **Table:** `?AddSuccessfulBlockParry@... -> 006d7550` (witness 0x00839940) is replaced by `?SetAsBlocked@... -> 006d7550`.

## Gates (`land_check.sh` = r10's advisor gate + 7c + 7d; last line `ADV_N10_GATES_PASS`; results `logs/land_check.log`)
- Regrade of the two owners (strict leaf; 0x006D7550 in `HDR_AS_HEAD.txt`, the same two local models at HEAD), byte purity, pk_all, vtgate2.
- **7c:** rename equality for both owners (whole object). 0x00839940's map also carries three compiler-local `$L` labels renumbered
  by the extra declaration (same section and value; `lmap.py`).
- Owner link with 0x006D7490 as definer (HEAD's owner objects LNK2005 against it on AddSuccessfulBlockParry; the new ones do not), header equivalence of the CTCHeroExperience.h includers (4b), residual-binder census.
- Tracker: moves == `EXPECTED_MOVES.tsv` (none; 0x006D7550 stays agree_pdb under its right name), then booking.
- Changes `reloc_bindings.tsv` (1 replace).

## Not in this kit (FINDINGS.tsv)
The other DUPLICATE_SELF lines: 0x00592DFB / 0x005F8578 (F1) and the ten BuildTreeArray selves (F2).

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n10 \
      "land: 0x006D7550 is CTCHeroExperience::SetAsBlocked, called by OnHit on a blocked hit, not a second AddSuccessfulBlockParry (naming kit n10)" \
      "DUPLICATE_SELF settled by Ego_r and FableWin order (SetAsBlocked sits before OnRegionLoad) and by the callers; bytes and relocations equal under the rename."
