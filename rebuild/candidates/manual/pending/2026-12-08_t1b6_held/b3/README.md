# T1B6 b3: 0x00DC0FF0 NScript::CQ_OakValeBanditRaidScript::WatchForLevelChanges (new row). Independent of p62a180 / b1 / b2.

- Strict grade (STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH, test PASS (`00dc0ff0_TEST PASS`), EQ 1915 / 1915 at the first compile, no flags,
  no WARN.
- relsym (RELSYM.txt): every relocation bound; 0 TABLE_CHANGES lines.
- pk_all (pk_00dc0ff0.tsv): 14 EQ, 23 NOADDR, 5 NEQ. FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (124 landed includers; retail calls the cast map's
  operator[] COMDAT 0x00CD3D2E) keeps operator[] / insert / less / the pair ctor out of this object (9 NEQ without it, same EQ 1915). The five
  left (~CScriptGameResourceObjectMovieBase, ReleaseData<CScriptGameResourceObjectScriptedThingBase>, the pair dtor, _Rb_tree::_M_erase /
  clear) are emitted NEQ by every landed cut-scene precedent checked: 0x00D6D670 (12 NEQ), 0x00D8BCD0 (6), 0x00D647F0 (3, map ctor/dtor
  out of line). A header-family residue, not this row's: FLAGS.tsv F6-4.
- ppcheck (worktree v main): same for the source and the test.
- Form: the generated-script shape of the landed sibling 0x00DC08C0 (TRetVoid _Fail_Val, `return _Fail_Val.Return();`, `for (; !false;
  Game->NewScriptFrame())`) and the cut-scene block of 0x00D6D670 (cast map, movie object, cached interface pointer around RunCutsceneMacro;
  ~CCountedPointer<CScriptGameResourceObjectMovieBase> declared out of line, 0x006E7AB0). The local `GateWalkPlayed` bool name is descriptive.
- EXPECTED_MOVES: none -> agree_pdb (two-PDB leaf; not tracker-run). Not in UNMATCHED_ROWS.tsv.
