# T1B6 b2: 0x00EBF390 NScript::CV_ParanoidWhispersScript::WatchForAngryTraders (new row). Independent of p62a180 / b1.

- Strict grade (STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH, test PASS (`00ebf390_TEST PASS`), EQ 1902 / 1902, no flags, no WARN.
- pk_all (pk_00ebf390.tsv): 9 EQ, 7 NOADDR, 0 NEQ (the row-local inline CTimer / CScriptThing bodies emit COMDATs equal to retail's
  out-of-line copies: ~CScriptThing, ??_G, GetPos, MsgIsHitBy, MsgIsHitBySpecialAbilityFrom, MsgIsHitByAnySpecialAbilityFrom, CTimer ctor/dtor,
  TRetVoid::Return).
- relsym (RELSYM.txt): every relocation bound in reloc_bindings; 0 TABLE_CHANGES lines.
- Form: the generated-script shape of the landed sibling 0x00EBFD10 (TRetVoid _Fail_Val, `return _Fail_Val.Return();`, `for (; !false;
  Game->NewScriptFrame())` with the terminate check first). It is what reproduces retail's per-site inline split (loop-top exit expands ~CTimer
  + both ~CScriptThing; six exits expand ~CTimer only; four call ~CTimer); a `while (!IsActiveThreadTerminating())` loop gives 2005 bytes. No
  pragma, no inline flag.
- Row-local inline bodies after the headers (GetPos, MsgIsHitBy, MsgIsHitBySpecialAbilityFrom, MsgIsHitByAnySpecialAbilityFrom, IsDead,
  ~CScriptThing, CTimer members), as the landed precedents 0x00ED9790 / 0x00E6AD20 / 0x00EBFD10 do; no header changed.
- EXPECTED_MOVES: none -> agree_pdb (two-PDB leaf; not tracker-run). Not in UNMATCHED_ROWS.tsv.
