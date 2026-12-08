# T1B12 b2: 0x00CE1C90 NScript::CHeroBoastsScript::ControlNewBoast (new row, 8414 B)

Oracle `T1B12_b2` ($S/batch/T1B12_b2_oracle.tsv), prefix T1B12_, run name b2. Independent of b1; no header touched; EXPECTED_MOVES
`- -> agree_pdb` (two-PDB leaf, bound at HEAD by the caller 0x00CE1AF0). Not in UNMATCHED_ROWS.tsv.

- Strict grade: RELOCATION_MATCH, test PASS (`00ce1c90_TEST PASS`), no WARN. relsym 0 problems; ppcheck same.
- Form: plain C++. CHeroBoastsScript has no engine header: declared in the row over engine/CLevelScriptBase.h (Ego_r.pdb: base
  CLevelScriptBase<CQ_SunnyvaleMasterData> 0x5C, then CurrentQuest / TheBoast), with the 41 boast members (each spelling in both PDB sets).
  The spawn uses the shared engine/CSpawnedFunc1.h (FORCEINLINE ctor, header contract) and CScriptBase::AddSpawnedFunction.
- Probes: the implicit "" second argument builds its temporary before the new-expression (7529); the explicit CCharString("") is EQ.
- Per-TU opt-in (existing macro): FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY drops a NEQ ~CSpawnedFuncBase copy (0x00CDD4C0, not
  leaf-referenced); leaf EQ with or without.
- Pick-any: pk_all 1 EQ / 0 NEQ / 2 NOADDR, pvr 0 / 0 (logs/PKPROOF.txt). ??_G?$CSpawnedFunc1<CHeroBoastsScript,CCharString> (retail ??_E
  0x00CE6C10) is symeq bb36538a2f4e to the landed 0x00CE6C10 row's object recompiled at $W HEAD (logs/SYMEQ.txt).
- reloc_bindings: added 1 (TABLE_CHANGES: the template vftable 012c3b88), deleted 0, respelt 0.
