# T1B4 batch b2: 0x00D720E0 NScript::CQ_HangingTreeGoodScript::CHTG_Audience::Alloc (lands AFTER run p0d72160)
- 1 row, RELOCATION_MATCH + test PASS, strict headers + strict leaf, graded on run p0d72160's HEADERS overlay. Oracle `T1B4_b2`.
- Form: the in-class Alloc of the sibling 0x00D731A0 (NESTED_ALLOC_FORM.md), through p0d72160's opt-in FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS;
  the anonymous-namespace address-taker is scaffolding (as 0x00D731A0).
- relsym (logs/RELSYM.txt): operator new and DeleteData bound; the ctor 0x00D72160 is bound by this batch's add (run p0d72160's respelt self).
  The Alloc symbol itself is already bound at 0x00D720E0 (witness 0x00D6F4B0). No line deleted or respelt.
- COMDAT copies (pick-any, logs/pk_00d720e0.tsv): 3 EQ, 0 NEQ, 2 NOADDR.
