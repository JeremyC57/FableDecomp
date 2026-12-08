# Landing t1b12_b2 (2026-12-08): 0x00CE1C90 NScript::CHeroBoastsScript::ControlNewBoast

Agent T1B12 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B12.md`), coordinator account A. Agent README: AGENT_README.md.

## The row
- New row, 8414 bytes. It grades RELOCATION_MATCH + test PASS under strict headers and strict leaf.
- Plain C++: no pragma, no flags, no header change.
  - CHeroBoastsScript has no engine header. It is declared in the row over engine/CLevelScriptBase.h, with 41 boast members, all in two-PDB
    spellings.
  - It uses the existing per-TU macro FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY.
- 2 inferred statements (AGENT_DEBT.tsv).

## Landing (batch_template)
- vland: 1 win; objcheck9 0 bad.
- reloc_bindings: 42 adds by vland, 0 deleted, 0 respelt.
  - The adds are the vftable `??_7?$CSpawnedFunc1@VCHeroBoastsScript@NScript@@VCCharString@@@@6B@` 0x012C3B88 and the 41 boast-member callee lines,
    all witnessed by 0x00CE1C90.
  - The agent's TABLE_CHANGES add for the vftable was then a duplicate (apply_table "dup add", nothing else written). That is harmless.
- Tracker:
  - 0x00CE1C90 is newly landed (agree_pdb);
  - 0x012C3B88 and 19 unlanded boast callees enter the tracker as agree_pdb through their new bindings.
- Multi-target lines: 21 -> 21.

## Pick-any
- pk_all: 1 EQ / 0 NEQ / 2 NOADDR.
- `??_G?$CSpawnedFunc1<CHeroBoastsScript, CCharString>` is symeq bb36538a2f4e to the landed 0x00CE6C10 object, recompiled at the agent's HEAD.
