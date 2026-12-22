# DTOR_HOMES: the fourteen destructor homes that older sheets covered together with their callers (16 blocks; homes only)
(SR25, reading only: nothing compiled by me. HEAD 5af3fec296. Drafts in src/ are NOT compiled: thirteen copied from the older sheets, 00450dab with a full header comment. No caller is edited: each binds the right name (00cb01b0) or a private stand-in; checked, no stand-in is used for a second address or is another row's self.)

## Names (sources as in the older sheets, checked again; exact symbols in rows.tsv; no descriptive line)
- ~_List_base (5-byte jump twin = ~list, rule LISTDTOR): 00450dab COpinionTransientOffset (3 blocks); 0065f1c8 CIntelligentPointer<CThingBuilding>; 0065f22c CIntelligentPointer<CThingTrackNode>; 006605fa / 00660628 / 0066063f / 00660656 CCountedPointer of CVillageTaskTorch / Patrol / PickCrops / SecuritySweep; 0066a1c0 CCountedPointer<CCreatureActionBase>. Element types: Ego_r.pdb members of the calling class.
- ~vector: 0045322c NSpeechGainManager::CDialogueLayerDef; 00453483 COpinionDeedReactionDef; 004dfa66 CMultiStaticMeshEntryDef. FableWin.pdb has the three spellings (one PDB); the callee's landed name gives the same element.
- 004543af ~_Rb_tree of map<long, CCharString> (Ego_r.pdb CGlobalDef::ConversationCameras; callee clear 00453607 landed with this key).
- 00472038 ~_Vector_base<EOpinionAttitudeType> (its only reference is the jump 00472033 = ~vector; landed pair 004df54f / 004df554).
- 00cb01b0 ??1CAMEvent@@QAE@XZ (DirectX SDK Summer 2004, wxutil.cpp; all eight callers bind it; stays strong, keeps its Vendor-proof line).

## Rows to edit (14, homes only): replace each file by src/<address>.cpp
00450dab first (3 blocks), then the others in any order (1 each). Donors: 005931f5 / 0066066d (size-mode list), 004ab420 (0066a1c0, speed mode: `add esp,4`), 004533e3 (~vector), 004518e1 (tree), 004df554 (base).

## Settled: do not decide again
- 004543af no longer waits: 00cd29f0, 00cd3211 and 00cd22c0 have the key int at HEAD, so the <long> name is free (gen check: no row has it as self).
- The callers' edits of the older sheets (0065b598, 00458a4f, 00456dc0, 004792cf, 006866f0, 004e3210, 00719cb0) are not needed for the link: alias, leave.
- Callees with a stand-in self at HEAD (00450855, 0065fe38, 0065fe9a, 0065fecb, 0065fefc) are on nobody's list and block nothing; drafts for them exist in LISTBASE_1 and VILLAGE_LISTDTOR if somebody wants them later.
- If a list template complains about an element type, take the define block of the landed 0066066d.
- 00451981 of the same old name is built in DEFDTOR_2 (SR26): not here.
- Tests that declare the old names: kit_tests.py.

## Other sheets
- Replaces for these rows: VILLAGE_LISTDTOR (6), MEMBERDTOR (004dfa66 0066a1c0), GLOBALDEF_DTORS (0045322c 004543af), OPINIONDEED_DTORS (both), CAMEVENT_DTOR (all of it), LISTBASE_1 (00450dab: leave its opinion half out of that kit), DIALOGUELAYER_VEC (0045322c). What is left in those sheets is not on the link list, except the eight list homes of LISTBASE_1.
- All 14 are claimed by B.

## Read or inferred
- Read: all homes, their bytes and callers, PDB name sets, selves at HEAD. Inferred: that the drafts give the bytes.

STATUS: READY TO TRY (compile the 14 drafts)
