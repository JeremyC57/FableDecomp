# MC2_CF_1: the Codex pass 33 arena group (CFanMarker::Main 0x00CF4EC0, CEntranceGuard2::Main 0x00CF0D20 + 15 owner replacements)

Gate (origin/FullDecomp 56598336ef, 2026-12-19, after the evidence-comment fix): KIT_MC2_CF_1_GATES_PASS. regrade 17/17 MATCH or RELOCATION_MATCH with PASS (strict headers +
strict leaf); pk_all EQ 277 NOADDR 156 NEQ 0; vtgate2 12 objects with a vftable, all 12 as recorded in VT_ACCEPT.tsv (no-RTTI NScript
tables, vtnortti); strong-definition pre-check 17 row objects, 0 clashes; link 0 LNK2005/LNK1169; orphans 0; moves 2/2.

Source: the Codex pass 33 files (rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return: rows/00cf4ec0, rows/00cf0d20,
rows/00d9c680, respell/<addr>), used as owner-checks/arenagroup63/README.md prescribes the set; the Main bodies are the in-class methods
of engine/CQ_ArenaHoldingScriptScript.h / CQ_HobbeToothContestScript.h landed with the pass 33 header patch 76806299f3. Main approved
the whole set as one kit (2026-12-19).

## Why a group
- The fan row alone: its body inlines to retail only with the registered factories referenced in the TU (without them 6088 B, not a
  match). Those references make the row TU emit pick-any copies of seven landed strong homes (strongdef S2_SUBDEF-4: 00D99E40, 00CDF120,
  00CF0C40, 00CF4DF0, 00D9C560, 00D9E190, 00D9C680). pass 33 replaces those owners (and the arena siblings 00CF0D00, 00CF0CE0, 00CF4EA0,
  00CF4E90) with sources built on the same in-class headers, so every copy is the same pick-any body; the guard row 00CF0D20 is the home
  of the Guard Main the replaced 00CF0C40 TU emits.

## Rows (new)
- 0x00CF4EC0 ?Main@CFanMarker@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ, 6164 B incl. the chat switch tables, RELOCATION_MATCH at the
  base flags, test PASS (39,280 conversation / attack / cancellation cases + 4,096 factory cases). Entity vtable 0x012C657C slot 1.
- 0x00CF0D20 ?Main@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ, 2755 B, RELOCATION_MATCH, test PASS (22,464 greeting /
  attack / cancellation cases). Entity vtable 0x012C6174 slot 1.

## Owners replaced (OWNERS.tsv, FILES replace; 15, grade from the gate's strict regrade, every test PASS)
| address | self | grade | source |
|---|---|---|---|
| 0x00CF0C40 | CEntranceGuard2::Alloc | RELOCATION_MATCH | Codex pass 33 respell/00cf0c40 |
| 0x00CF0D00 | CEntranceGuard2 ??_G | RELOCATION_MATCH | Codex pass 33 respell/00cf0d00 |
| 0x00CF0CE0 | CEntranceGuard2::GetParentScript | MATCH | Codex pass 33 respell/00cf0ce0 |
| 0x00CF4DF0 | CFanMarker::Alloc | RELOCATION_MATCH | Codex pass 33 respell/00cf4df0 |
| 0x00CF4EA0 | CFanMarker ??_G | RELOCATION_MATCH | Codex pass 33 respell/00cf4ea0 |
| 0x00CF4E90 | CFanMarker::GetParentScript | MATCH | Codex pass 33 respell/00cf4e90 |
| 0x00CDF120 | CIsThingAlive::operator() | MATCH | Codex pass 33 respell/00cdf120 (landed self-contained test kept: the pass 33 test links a CNecropolisGhost subject this set does not provide) |
| 0x00D99E40 | CQ_HobbeToothContestScript ctor | RELOCATION_MATCH | Codex pass 33 respell/00d99e40 |
| 0x00D9C560 | COrchardFarmFarmer::Alloc | RELOCATION_MATCH | Codex pass 33 respell/00d9c560 |
| 0x00D9E190 | CQ_HobbeToothContestScript::Alloc | RELOCATION_MATCH | Codex pass 33 respell/00d9e190 |
| 0x00D9C680 | COrchardFarmFarmer::Main | RELOCATION_MATCH | Codex pass 33 rows/00d9c680 |
| 0x00D9E1E0 | CQ_HobbeToothContestScript ??_G | RELOCATION_MATCH | Codex pass 33 respell/00d9e1e0 |
| 0x00D9C600 | COrchardFarmFarmer::GetParentScript | MATCH | Codex pass 33 respell/00d9c600 |
| 0x00D9C660 | COrchardFarmFarmer ??_G | RELOCATION_MATCH | Codex pass 33 respell/00d9c660 |
| 0x00D9A160 | CQ_HobbeToothContestScript::OnPersist | RELOCATION_MATCH (33 B) | MC2's own respell, not pass 33: the shared pass 33 CQ_HobbeToothContestScript.h in place of the local class model and its out-of-line ctor; the one-line body unchanged; landed test kept |
- The last four were added after the first full gate: with the ctor 0x00D99E40 and farmer Alloc 0x00D9C560 homes now pick-any, the
  selection-change check (tools02g) found those four landed TUs defining them strongly as local scaffolding.
- Evidence comments (coordinator point 3, 2026-12-19): each replaced owner source carries HEAD's evidence block verbatim (the
  `// Retail:`, `// Identity:`, `// Callees:`, `// Data:`, `// Layout:`, `// Shape:`, `Was landed as`, `Plan phase` lines and the rest
  of the contiguous block after the Leaf line) right after its Flags line. Lines that named the old local class model, the landed
  Alloc / ctor TU as the class model, or the dropped user-declared destructor are reworded to the shared pass 33 header and marked
  `(pass33 respell, 2026-12-19)` (17 lines in 11 files; tools: cf/headblock.py). No replaced source has a line-pinned assert; regrade
  17/17 after the shift.
- Line 1 of each replaced source keeps the landed description (all of it: 0x00D9C680's runs to three lines); the Leaf / Inline-budget / Flags lines follow the kit order. pass 33
  tests whose landed catalog pattern differs from `<addr>_TEST PASS` (PASS_<addr>, AUTO_TINY_..., CLandscapeBackgroundPatch_...) print
  that pattern next to their own.

## Vftables
- vtgate2 finds no RTTI for the NScript classes (retail vftable not found). vtnortti (retail tables from reloc_bindings) reads every
  slot OK for all 12 objects (logs/vtnortti_*.txt, VT_ACCEPT.tsv). RETAIL_LONGER only because the next dword is slot 0 of the adjacent
  table: CLevelScriptBase<CQ_SunnyvaleMasterData> 0x012C2EEC + 5 -> ??_7CLevelScriptBase<CalextestData> 0x012C2F00; CIsThingAlive
  0x012C32F0 + 3 -> ??_7CKG_Gate 0x012C32FC; CPredicateBase 0x012C2FF4 + 3 -> ??_7CPersonalScriptMainScript 0x012C3000.

## Names
- PDB spellings (Ego_r.pdb / FableWin.pdb) for every self; no NAME_FIXES. pass 33's REQUIRES (00CBD510 ??1CScriptBase, 00CD4470
  ??1CTimer) are already on origin.

## Landing
- Queue subject: `land: MC2_CF_1, the arena fans and entrance guard get their Mains with the Codex pass 33 arena group, 2 rows (missing-code kit MC2_CF_1)`
- Body: `Adds CQ_ArenaHoldingScriptScript::CFanMarker::Main 0x00CF4EC0 and CEntranceGuard2::Main 0x00CF0D20 from the Codex pass 33 source (in-class bodies of the landed pass 33 headers), both RELOCATION_MATCH with passing tests, and replaces their fifteen companion owners (the arena Allocs, deleting destructors and GetParentScripts, the Hobbe tooth contest ctor, Allocs, deleting destructors, OnPersist and orchard farmer Main and GetParentScript, CIsThingAlive::operator()) with the pass 33 sources (OnPersist respelt on the same shared header) so every copy the shared headers emit is one pick-any body. NScript vftables are checked without RTTI (vtnortti).`
