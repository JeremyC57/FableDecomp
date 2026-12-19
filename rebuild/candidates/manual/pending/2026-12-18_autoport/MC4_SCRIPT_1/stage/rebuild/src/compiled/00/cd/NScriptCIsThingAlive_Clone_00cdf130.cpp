// NScript::CIsThingAlive::Clone() const -- a heap copy of the predicate (new CIsThingAlive(Thing))
// Leaf: ?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDF130, 48 bytes. Slot 1 of the CIsThingAlive vtable 0x012C32F0 (engine/CIsThingAlive.h);
//   Ego_r.pdb + FableWin.pdb ?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ. Callees: operator new 0x00BFEA1A (0x10 bytes),
//   CScriptThing's copy constructor 0x004ABE90 (the inline CIsThingAlive(const CScriptThing&) stores the vtable 0x012C32F0, then copies Thing +0x04).
// TU (Option S, the thin-row pattern of 0x0043E420): Clone is an inline virtual (engine/CIsThingAlive.h FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27),
//   so every TU that builds a CIsThingAlive emits it as a pick-any COMDAT with the vtable; 174 landed objects do, and a strong definition here
//   would clash with them (gate strong-definition pre-check). The parent is the landed CQ_BanditCampScript::CGate1GuardOuter::Main 0x00D01630,
//   whose copies of Clone, operator() 0x00CDF120 and the scalar deleting destructor 0x00CDF160 are all EQ to retail.
#include "../src/compiled/00/d0/NScriptCQBanditCampScriptCGate1GuardOuter_Main_00d01630.cpp"
