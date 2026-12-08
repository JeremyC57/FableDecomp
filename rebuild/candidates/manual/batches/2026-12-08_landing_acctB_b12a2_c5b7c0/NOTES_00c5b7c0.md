# 00c5b7c0 CSalSwBaseVoice::Update -- B12A run 2 (2026-12-08): MATCHED, land-ready pending the coordinator's respell (1 grade)
## Name (from the PDBs / SDK)
- No Ego_r / FableWin / Ego_d name: grep of CSalSw / CSalBufferBase / ProcessSamples@ / SetNextPlayBuffer / ProcessSilence@ /
  StereoFilter@ / ProcessLP@ / ProcessEQ@ / CSoftwareVoice / CStateVariableFilter in egor_pdb_names.tsv, fablewin_pdb_names.tsv and
  egod_carved_names.tsv: 0 hits each (2026-12-08). Naming basis: vendor-code rule (owner 2026-11-04), D3 (GameCODA uses the SDK names),
  best-guess rule (owner 2026-11-25: a GameCODA SDK name is a one-source name; the 11-08 'no SDK' line is superseded by these). Name = the GameCODA SDK symbol
  ?Update@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z (SalSwBaseVoice.obj, release + debug archives; park50 SDK_CALLS.tsv), the spelling
  engine/CSalSwBaseVoice.h already declares (virtual Update(CCodaSource*,CREFTIME)); 0x00C5B7C0 sits in four retail vtables
  (0x012B5C84, 0x012B5CF4, 0x012B5D94, 0x012B8B04). One-source (SDK) name under the 2026-11-25 rule: the coordinator adds a
  descriptive_names.tsv line (basis: GameCODA SDK symbol). Manifest today: _gapscan::sub_00c5b7c0.
## What made it land-ready
- Primary: wfm1 row source unchanged (pending/2026-12-01_wfm1_matches/rows/00c5b7c0/00c5b7c0.cpp), stock flags /O2 /Oy /W3, stock
  headers: RELOCATION_MATCH 1330.
- Test: the wfm1 test is a standalone model (vt PASS WITHOUT the row object) -> replaced by park50 whole-voice/update_test.cpp
  (6,144 production-linked scenarios): vt PASS with the row object, LINK_FAIL without; mutant ProcessSilence(nSamples+1) FAIL.
- Strict vland: RELOCATION_MATCH PASS; 7 WARN RELOC_NAME, each explained (the LANDED label is the wrong one):
  - 6 callees (0x00C5B480 / 0x00C5B300 / 0x00C5AF50 / 0x00C5AFC0 / 0x00C6BAE0 / 0x00C6B9D0) carry descriptive CSoftwareVoice /
    CStateVariableFilter labels; the row binds the GameCODA SDK spellings the shared headers declare (NAME_FIXES.tsv, sources).
    Basis: D3 (GameCODA SDK names) + the 11-25 one-source rule; these are descriptive in-house labels, not proven names.
  - ?GetDesc@CSalBufferBase@@QBEABU_CBUFFERDESC@@XZ -> 0x00C3C4A0: HEAD already binds this exact spelling there (reloc_bindings,
    source 0x00C35E30); 0x00C3C4A0 is a folded 4-byte accessor with four bound aliases, labelled NCreatureMode::CModeBlock::GetAnimFilter.
    Pre-existing propagated label on a folded alias (EXTRA_RULES vendor-wave line: RELOC_NAME against an old label is accepted).
- Copies: pickany_vs_retail on the lander's object lists none bound elsewhere; the emitted ?StereoFilter@CSalSwBaseVoice COMDAT is EQ to
  retail 0x00C5AFC0 (pk_row.py); no vtables / ??_G emitted. Other emitted inline accessors are not bound in reloc_bindings (pk_all.py: 28 NOADDR, 0 NEQ; StereoFilter
  is NOADDR there too but has a retail home, checked EQ above).
- Open (RESULTS row 29): "existing caller and owner conflicts remain" = the landed CSoftwareVoice / CStateVariableFilter owner rows use
  their own class models; respelling them onto CSalSwBaseVoice / CSalSwFilter is the coordinator's (NAME_FIXES.tsv).
