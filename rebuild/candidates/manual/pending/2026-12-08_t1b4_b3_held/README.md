# T1B4 batch b3: 0x00D32630 NScript::CQ_EndGameBossBattleScript::JackOfBladesPhaseWatcher (656 B)
- 1 row, RELOCATION_MATCH + test PASS, strict headers + strict leaf. Oracle `T1B4_b3`. Independent of the two runs (no header touched).
- Form: the landed sibling JackOfBladesBossFightCutscene 0x00D321C0 (same defines / includes / declared-only specialisations).
- Inline budget: retail expands the MovieBase dtor at the hero-wait thread-exit pads and calls 0x006E7B80 at the normal end; plain C++
  gives 638 B (VC7.1 also expands the end and merges it into the pad). `#pragma inline_depth(0)` round a closing `return` (the landed
  0x00D73F40 / 0x00D33280 device, same compiland as 0x00D33280) gives EQ 656.
- relsym (logs/RELSYM.txt): every relocation already bound in HEAD; self already bound (witness 0x00D30030). No TABLE_CHANGES line.
- Leaf name in both PDB name sets (Ego_r 0x00D3D6A0, FableWin 0x036F43B0); no descriptive line.
- Comment-only edit (Identity line) after the strict vland; re-confirmed EQ 656 with cmp.sh and rebuilt payload.json from the edited source.
- No $A/HEADERS file is on this row's include path (the overlay holds only CPlayerGui.h, NPlayerGui_CDrawTargetInfo.h, CQ_HangingTreeGoodScript.h).
- One try at a pragma-free spelling (drop the declared-only ~CCountedPointer<MovieBase> and/or the pragma): 621 B, worse; kept.
- COMDAT copies (pick-any, logs/pk_00d32630.tsv): 11 EQ, 5 NEQ, 22 NOADDR. NEQ (ours v retail bytes):
  ??1CScriptGameResourceObjectMovieBase 0x006E7B80 (25 v 66), CCountedPointer<STB>::ReleaseData 0x007E70E0 (53 v 53),
  ??1pair<const CCharString,STB> 0x00CD27B4 (78 v 19), _Rb_tree::_M_erase 0x00CD344A (125 v 123), _Rb_tree::clear 0x00CD3699 (51 v 41).
  Four of the five (all but ReleaseData) are emitted NEQ identically by the landed same-compiland sibling 0x00D321C0
  (logs/pk_sibling_00d321c0.tsv: its fifth is STB operator= 0x008ABD10). ReleaseData 0x007E70E0 is new to this TU pair. Not
  scaffolded away: making the map / STB bodies declaration-only would lose the expanded first-exit pad. Coordinator decides.

**Superseded 2026-12-08:** agent T1B5 proved all four pick-any conditions and 0x00D32630 landed (`batches/2026-12-08_landing_t1b5_b1`).
