# T1B10 b1: 0x00E83D50 NScript::CV_FisticuffsClubScript::ActivateFisticuffsAtNight (new, 2948 B)

- Grade (strict headers + strict leaf, `$A/t2/grade.sh`, oracle `T1B10_b1`): RELOCATION_MATCH PASS, test `00e83d50_TEST PASS`.
- Plain C++, existing per-TU opt-ins only; no header change, no pragma, no flags. Generated FOR form (`if (false) {} else for`) on the
  endless loop and on the six-fighter loop: with plain `for`s VC7.1 expands spawn.IsAlive() and the ring block's ~CTimer exits inline
  (2964 v 2948); with only one of the two guards the size stays 2964; with both, EQ once the counter is declared before `spawn`
  (retail zeroes edi before the out-of-line CScriptThing ctor call 0x006E7B40).
- 0x00E8435A: retail calls the night loop's ring.IsAlive() through the vptr (a by-value local is devirtualized: `(&ring)->` and
  `static_cast<const CScriptThing&>` both stay a direct call); written as `reinterpret_cast<const CScriptThing&>(ring).IsAlive()`, the form
  the landed 0x00D6A560 (CHTE_FreedomFighter::Main) uses for the same retail shape.
- Inline CScriptThing::IsAlive is `!PImp.IsNull() && PImp->IsAlive()`: the `PImp.Data && PImp.Data->IsAlive()` and `if (!PImp.Data) return
  false; ...` forms emit a NEQ pick-any copy of 0x004AB130 (eax v ecx / 30 v 28 B); this one is EQ (logs/pvr_00e83d50.txt).
- Pick-any: pk_all 10 EQ / 0 NEQ, pickany_vs_retail 9 EQ / 0 NEQ (logs/PKPROOF.txt). relsym: 0 problems (logs/RELSYM.txt).

## Names (NAME_FIXES.tsv, needed by this row)
- The leaf calls 0x00E84980 as `?GetLeaderName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ` (Ego_r.pdb + FableWin.pdb; the
  class has no GetChampionName in either PDB). The landed row `NScriptCVFisticuffsClubScript_GetChampionName_00e84980.cpp` defines the
  made-up `?GetChampionName@...` (vland: WARN RELOC_NAME). Respell that row's self to GetLeaderName at landing (one address, one name).
- The landed selves of 0x00E848E0 (`?GetFighterName@CV_FisticuffsClubScript@@...`) and 0x00E84A20 (`?IsKnotholeGladeNotAPunchClub@
  CV_FisticuffsClubScript@@...`) lack the NScript namespace; the leaf calls the PDB spellings (`...@NScript@@...`). No reloc_bindings line
  binds any of the three addresses at HEAD.

## reloc_bindings
TABLE_CHANGES.tsv is header only. The leaf needs (as T1B9's landing, vland adds the callee bindings): `?GetFighterName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ 00e848e0`,
`?GetLeaderName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ 00e84980`, `?IsKnotholeGladeNotAPunchClub@CV_FisticuffsClubScript@NScript@@QAE_NXZ 00e84a20`.
Deleted / respelt: none by this batch (the three NAME_FIXES respells change the callee rows' selves, not table lines).
