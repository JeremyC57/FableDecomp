// CVillageTaskHorn::CVillageTaskHorn(CThing& thing) -- a village task for the thing: remember it (PHorn) with no creature assigned yet
// Leaf: ??0CVillageTaskHorn@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3 /d2inlS10
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065EDBA, 50 bytes, thiscall, `ret 4`. Vtable 0x0125A8D8.
// Identity (proven): it stores vtable 0x0125A8D8 whose RTTI is .?AVCVillageTaskHorn@@; Ego_r.pdb ??0CVillageTaskHorn@@QAE@AAVCThing@@@Z and members
//   PHorn (CIntelligentPointer<CThing>, +0x08) / CreatureAssignedToTask (CIntelligentPointer<const CThing>, +0x10); its caller is CTCVillage::UpdateHornTasks 0x0065BE6C.
//   The manifest's "CVillageTaskHorn::CVillageTaskHorn" is propagated across byte-identical bodies.
// Callees: CBaseObject::CBaseObject() 0x0099A380, CIntelligentPointer<CThing>(CThing*) 0x004A96F0, CBaseIntelligentPointer::
//   CBaseIntelligentPointer() 0x00A01B10 (then the CIntelligentPointer<const CThing> vtable 0x01237F1C, inline).
// Shape (family M181, representative 0x0065ED08): base, vptr, then the members in declaration order. Size TU (`push [esp+0Ch]`).
// The class has its functions in village_tasks.obj; this one stands in tc_village.obj in Ego_r.pdb and FableWin.pdb, so its body is in the class.
// Thin row: the file of its first user, CTCVillage::UpdateHornTasks 0x0065BE6C, makes the function.
#include "../src/compiled/00/65/CTCVillage_UpdateHornTasks_0065be6c.cpp"
