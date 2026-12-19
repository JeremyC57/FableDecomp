# LF_SPAWN1_1: 0x00D97360 is CSpawnedFunc1<NScript::CQ_HobbeCaveScript,CScriptThing>::SuspendableProcess

Coordinator link-first hand kit: the NAME_FIXES line of MCH_JAMES_1 (landed 4a139f3977).

**Rows (1).** 0x00D97360 `?SuspendableProcess@?$CSpawnedFunc1@VCQ_HobbeCaveScript@NScript@@VCScriptThing@@@@UAEXXZ` (was `?Fire_CDispatcher_00d97360@CDispatcher_00d97360@@QAEXXZ`, an address-named placeholder).

**Evidence.** FableWin.pdb 0x03B15CF0 (one PDB name set). 0x00D97360 is slot 4 of vtable 0x012D613C, the CSpawnedFunc1<CQ_HobbeCaveScript,CScriptThing> vtable that CJames::Main 0x00D95910 stores (MCH_JAMES_1 checked all 7 slots); the vtable dword is its only reference. Since MCH_JAMES_1 landed, its ??_7 references the PDB spelling, which no row defined: a link item.

**Row.** The LF2_SCRIPTTHING_1 form of the landed sibling 0x00D9D8F0 (CQ_HobbeToothContestScript): engine/CSpawnedFunc1.h's in-class slot 4 body emitted by an explicit member instantiation, the parent class from engine/CQ_HobbeCaveScript.h. The local event / dispatcher model is gone.

**Tables.** self_symbols line replaced; manifest relabel to CSpawnedFunc1<NScript::CQ_HobbeCaveScript,CScriptThing>::SuspendableProcess.

**Moves (1).** 0x00D97360 standin -> agree_pdb.

## Landing
- Queue subject: `land: 0x00D97360 is CSpawnedFunc1<NScript::CQ_HobbeCaveScript,CScriptThing>::SuspendableProcess, the name CJames::Main's vtable refers to, 1 row, 1 tracker move (LF kit LF_SPAWN1_1)`
- Body: `The NAME_FIXES line of MCH_JAMES_1: slot 4 of vtable 0x012D613C was an address-named placeholder; FableWin.pdb 0x03B15CF0 names it. Rewritten as the explicit instantiation of engine/CSpawnedFunc1.h's slot 4 body, as the landed sibling 0x00D9D8F0.`
