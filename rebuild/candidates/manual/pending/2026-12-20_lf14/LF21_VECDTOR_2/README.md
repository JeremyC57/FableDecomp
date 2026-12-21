# LF21_VECDTOR_2: vector<CScriptGameResourceObjectScriptedThingBase>::~vector leaves the shared ?CActiveFile_OnReadFinished stand-in for its PDB name, its range destructor takes the __destroy_aux spelling its landed erase caller binds, and RunCutsceneMacro declares the destructor instead of emitting a differing copy

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_VECDTOR_2.tsv`, `logs/edits.patch`). Built at 29e8ea39dc. Gated at 29e8ea39dc: `KIT_LF21_VECDTOR_2_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x00CD319B `??1?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAE@XZ` (was `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z`), 0x00CD2725 `??$__destroy_aux@PAVCScriptGameResourceObjectScriptedThingBase@@@std@@YIXPAVCScriptGameResourceObjectScriptedThingBase@@0ABU__false_type@0@@Z` (was `??$__destroy_aux@PAVCScriptRecord16@@@std@@YIXPAVCScriptRecord16@@0ABU__false_type@0@@Z`).

**Headers.** none. Explicit instantiations of the shared stlport/fable_containers.h ~vector (the landed 0x004DF9CC form) and __destroy_aux (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL, the landed 0x005BBF80 form) over engine/CScriptGameResourceObjectScriptedThingBase.h; one R4b caller declaration (the landed 0x00D67890 spelling).

**Basis.** The ~vector row takes its Ego_r + FableWin spelling, placed by its callers' bindings over a byte twin (0x00CD325F, the vector's _M_clear, bound as such by its caller 0x00CD36DF), the VECDTOR_1 witness. The __destroy_aux row is the range destructor it calls: bound under the exact STLport spelling by the landed vector<..>::erase 0x00CD3228 (compiled from the shared headers); the element stride 0x10 and slot-0 virtual call are the shared header class. STLport instance names are in no PDB set, so it gets a descriptive_names line (one-source:caller-binding; DESCRIPTIVE.tsv).
**Symbol map.** out_d1bddab846 has both OPEN.
**Callee respell.** The ~vector row's call moves from the made-up ?Consume_00cd2725@@YIXPAX0PAD@Z to the respelt __destroy_aux spelling (HAND line). The twin clear row 0x00CD325F's made-up binding of 0x00CD2725 (?AutoTinyFinishRead_00cd2725@@) was unresolved at HEAD and stays so (follow-up with the _M_clear twins).
**R4b caller declaration** (EXTRA_RULES 2026-12-19 R4b). Gate #1 stopped in 6b: RunCutsceneMacro 0x00CBFB7D emitted a referenced pick-any ~vector copy (38 bytes, destroy loop expanded) that differs from the home (35 bytes, calls __destroy_aux 0x00CD2725). The class-wide destroy opt-ins would make it identical but also turn its vector<C3DVector> copy NEQ, so the unit instead declares the one destructor (`template<> std::vector<CScriptGameResourceObjectScriptedThingBase>::~vector();`, as the landed 0x00D67890 does). Conditions: 1 the caller's census target is 0x00CD319B; 2 its leaf is unchanged (RELOCATION_MATCH); 3 only that COMDAT leaves (NEQ list 131 -> 129: that copy and its LEAF-REFERENCED mark); 4 gate 6b; 5 this line (R4B.tsv). Copy size HEAD 38 v retail 35: the header body expands __destroy_aux where retail calls it.
**Outside copies.** 6b lists pre-existing differing unreferenced copies of the two spellings in 0x00D3B010, 0x00D6D080, 0x00EB6AB0 (outside the kit's include closure: the CPCALL_2 / EVTGDEL_1 rule); 0x00DE4710's copies are IDENTICAL.
**Rows.** Both grade (RELOCATION_)MATCH (try at HEAD). Size-TU pragma after the includes (GOTCHAS F519-3), .text align 1 as at HEAD. Row-local CActiveFile / CScriptRecord16 models leave.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (4).** group 1 collision definer removed: ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z (0x00CD319B); wrong bindings fixed: 0x00CBFB7D / 0x00D67890 / 0x00DE4710 -> 0x00CD319B (each bound a non-row pick-any copy of the ~vector spelling), 0x00CD3228 -> 0x00CD2725 (the __destroy_aux spelling gets its retail definer); a differing referenced pick-any copy in 0x00CBFB7D removed.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00cd319b split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: vector<CScriptGameResourceObjectScriptedThingBase>::~vector leaves the shared ?CActiveFile_OnReadFinished stand-in for its PDB name, its range destructor takes the __destroy_aux spelling its landed erase caller binds, and RunCutsceneMacro declares the destructor instead of emitting a differing copy, 3 rows, 1 tracker moves (LF3 kit LF21_VECDTOR_2)`
- Body: `The scripted-thing handle vector's destructor takes its real STLport name, its element-destroy loop takes the name its erase caller already uses, and the cutscene macro runner calls the destructor instead of carrying its own differing copy. Built at 29e8ea39dc: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
