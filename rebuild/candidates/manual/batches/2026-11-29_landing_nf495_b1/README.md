# Landing nf495 b1 (2026-11-29): the binder units of Codex row 0x009F57A0 (7 rows, 7 units)

Retail's only caller of all 7 targets is 0x009F57A0 (CInputManager::Update), which stays held (see below).

- **0x00A03CB0 / 0x00A03CE0:** SetAsKeyboardCharacter / ...Repeat (descriptive) become `SetAsCharPressed` / `SetAsCharReleased`
  (Ego_r + FableWin; check492 extent and bracket IN; the Ego_r definition order matches retail).
- **0x00A5FAC0:** GetChar's second parameter goes from `unsigned char*` to `bool*` (R489-3).
- **wchar_t mangling (family ruling):** both PDB sets spell these three with native wchar_t (`_W`); the lane's VC7.1 default builds
  `unsigned short` (`G`).
  - The rows carry the PDB names in the `G` spelling. They are registered in descriptive_names.tsv as
    best-evidence:pdb-name-wchar-mangling, not proven.
  - The exact spelling is one flag decision for the whole `G` family (NF305 Q3), not a T3 line per row.
  - Lead: these rows have no landed caller, so they suit a per-row `/Zc:wchar_t` pilot.
- **0x00A66850 / 0x00A66B00:** the placeholders `?M@S@@QAEXPAD@Z` become CKeyboard / CMouse::EventScanEnd QBE, and
  **0x00A66B70** CMouse::EventScanStart becomes QBE. They are body ports onto the shared CKeyboard.h / CMouse.h.
  - The catalog Module of 0x00A66850 / 0x00A66B00 is now CKeyboard / CMouse.
  - Strict check: HEADER_POLICY at HEAD and after (no worse); 0x00A66B70 MATCH PASS.
- **0x01224250:** the datum `CUnprovenGlobal_013CB2F8` becomes `?GInkeyBuffer@@3VCInkeyBuffer@@A`, with one table replace line. Its
  Option S includer 0x009F49E0 regraded RELOCATION_MATCH PASS.
- **land_scripted:** 7 landed, 0 held; table replace 1, misses 0.
- **Tracker:** agree_pdb 31,447 -> 31,451, 0 new splits.

## Held: Codex 0x009F57A0
The row adds LNK4006 on `??0CInputEvent@@QAE@ABV0@@Z` (its pick-any copy against the strong landed 0x009E4850), the 0x00850A80 shape.
HP2 ported 0x009E4850; the row lands with that unit (landing hp2).
