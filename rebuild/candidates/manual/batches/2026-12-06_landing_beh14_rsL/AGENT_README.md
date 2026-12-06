# runs/rsL (agent BEH14): CThing vftable slot 43 owner 0x004C77D0 ported, with its binder 0x00833BA0 renamed (BEH13 ruling 1)
- 0x004C77D0 ?OnLevelUnload@CThing@@UAEXXZ (Ego_r + FableWin; was the QAE stand-in): port (R522-7): row-local CThing / CTCBase / pair models
  gone; engine/CThing.h FABLE_RETAIL_CTHING_ORIGINAL_VTABLE + engine/CTCBase.h (_SERIALISE IsToBeRemoved). New test links the row object.
- 0x00833BA0 CThingAICreature::OnLevelUnload (binder, self unchanged ?OnLevelUnload@CThingAICreature@@UAEXXZ): rename (R522-7). Its local
  CThing model already has a vptr (`virtual void v00();`) and CThingAICreature already declares OnLevelUnload virtual, so adding `virtual` to
  the base declaration changes no layout, slot or member: the qualified base call now binds ?OnLevelUnload@CThing@@UAEXXZ. HEAD vs new
  object: disassembly with relocations and symbol table identical once RENAME_MAP.tsv is applied (clc.sh compile of orig/ and rows/).
  Strict headers fail on the binder's pre-existing local CAIBrain / CThing / CThingAICreature models (logs/vland_new_strict.log, HEAD's
  state, unchanged); non-strict: RELOCATION_MATCH PASS (logs/vland_new.log).
- TABLE_CHANGES.tsv: replace ?OnLevelUnload@CThing@@QAEXXZ -> ?OnLevelUnload@CThing@@UAEXXZ (target 004c77d0, witness 00833ba0); apply_table
  --dry: replace 1, misses 0, multi-target 22 -> 22.
- Gates: pk_all 0 NEQ (NOADDR: the gained begin/end/IsToBeRemoved inline COMDATs on 0x004C77D0; the binder's 2 as HEAD). No ??_7 (GATE2 OK).
  Tracker (trksim): exactly EXPECTED_MOVES.tsv (0x004C77D0 agree_unverified -> agree_pdb; 0x00833BA0 stays agree_pdb).
- land_check pre: PASS through every stage but the claim test (tools/land_check_noclaim.py). Order: TABLE_CHANGES with the run. Independent of rsV.
- UNITS.tsv: 0x004C77D0 and its binder 0x00833BA0 form one unit (lands whole or not at all; neither is an Option S member). The run is ready
  ON RULING 2 (RULINGS_NEEDED): if adding `virtual` to the binder's callee declaration is ruled a port, the whole run holds (the owner alone
  would leave 0x00833BA0 binding a QAE alias to a UAE self).
- Includers: no landed row or test #includes either row file (grep of rebuild/src and rebuild/tests). recheck.py reads `// Leaf:` anywhere
  in the file (re.M), so the leaf line's position does not matter.
