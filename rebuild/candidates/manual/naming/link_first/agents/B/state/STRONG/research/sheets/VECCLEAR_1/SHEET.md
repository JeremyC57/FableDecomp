# VECCLEAR_1: eleven vector<T>::_M_clear that landed as OnReadFinished (15 blocks)
(SR25, reading only: nothing compiled by me. HEAD 5af3fec296. Drafts in src/ are NOT compiled.)

## Names
All eleven are `std::vector<T, std::allocator<T> >::_M_clear()` (protected: IAE), the STLport member that destroys the elements and frees the block. Two sources each:
(1) A's research NR/NR4/PROPOSALS.tsv (PROVEN): the PDBs hold the vector of this T in the same object; (2) read by me: retail calls the body only from operator= and _M_insert_overflow
of the vector of this T, and those callers are landed under their full names. ~vector has the same bytes, but it is called by destructors only (landed twins 004533e3, 00453406, 00cd319b, 00cd3c8b).
- 00460d67 CAtmosBankEntry; 0046131b CObjectFamilyEntry; 0046f68c CLensFlareElementDef; 00478469 CAppearanceModifierScalingDef; 004786ac CAbilityTrackDef; 00478a02 CAbilityTrackLevelDef
- 004e1bfb pair<CCharString, CTCBase::CRegisteredTCInfo>; 006568cf pair<C3DVector, CCharString>; 007890c7 pair<CIntelligentPointer<CThing>, long>
- 00cd325f CScriptGameResourceObjectScriptedThingBase; 00cd3d0b CScreenFilterSThingByPass
No descriptive_names line (landed _M_clear rows of the same form 0046ee0a, 0046638b, 004eb80e, 005fa018 have none).

## Rows to edit (22; exact symbols in rows.tsv)
- 11 homes: replace the file by src/<address>.cpp. Donors: 0046ee0a (35-byte form), 004dcfbb (14-byte form: a class element without destructor in size mode).
- 7 callers, one line each: 00476cbb 0047a1e9 00478dd6 004e3526 00656d5e 00cd36df 00cd3dcd: `void _M_clear();` goes from `public:` behind `protected:` in the row's own std::vector.
- 3 callers become vector<T>::operator= with sources that graded (SR7): 0047832d 0047857d 004788ca. The made-up classes Vector<T> and EmptyTag go.
- 0047889d: its local struct CAbilityTrackLevelDefVector becomes std::vector<CAbilityTrackLevelDef> (rows.tsv says how), because it binds 004788ca.

## Settled: do not decide again
- Two parts if one kit is too big: part A = the 7 homes and callers without 0047832d 0047857d 004788ca 0047889d 00478469 004786ac 00478a02 0047a1e9 00478dd6; part B = those nine. No row is shared.
- 00460d67 and 0046131b: the element classes come from engine/CSoundDef.h and engine/CObjectFamilyDef.h (corrected at the second sheet: the first drafts had local models).
- 00478a02 calls the two-argument std::_Destroy 00478751, no tag (read in the bytes): FABLE_RETAIL_STLP_DESTROY_RANGE_FASTCALL_DECL, not the __destroy_aux switch. Its landed home has that self already.
- If a 35-byte draft pushes the tag differently, move the pragma line above the includes (form of 005fa018); no other change.
- Range destroys that the homes call: 00450a74 00450ab2 00450ace 00cd2725 00cd3625 have the right self at HEAD; 004dbe73 gets it in kit B_SH_RANGEHOMES_1; 004dbe8e and 00440bd0 are range-destroy homes (list of SR26 / sheet DESTROY_PAIR_1). Order does not matter: until then the alias table maps the name.
- Tests of the 11 homes and of the 3 operator= rows still declare the old names: update them (kit_tests.py).

## Other sheets
- Replaces for these rows: VECTOR_ASSIGN_DEFS (0047832d 0047857d 004788ca 0047889d and its "A holds" lines; 0046ee0a landed) and DESTROY_PAIR_1 (004e1bfb 004e3526 006568cf 00656d5e). What is left of VECTOR_ASSIGN_DEFS is 0046ed15, 0047616e; not needed here.
- UNINIT_1 names 00cd36df and 00cd3dcd as callers only: no clash, one-line edits.

## Read or inferred
- Read: all sources, retail bytes and every direct call of the homes, SR7/RECHECK.tsv. Inferred: that the drafts give the bytes (same form as the donors).

STATUS: READY TO TRY (compile the 11 drafts; the other rows are respells or graded recipes)
