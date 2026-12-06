// CThing::Alloc() -- the class-factory hook for thing type 15 ("THING"): `new (false) CThing(15)`, null when the thing manager refuses
// Leaf: ?Alloc@CThing@@SIPAVCClass@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CD4D0, 47 bytes, __fastcall static, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb
//   ?Alloc@CThing@@SIPAVCClass@@XZ (CThingManager::InitThingTypes 0x00522A20 registers it for type 15; its only code-pointer reference).
// In-class (landing beh10_rsA ruling 2, AUTH30 R2): FableWin.pdb marks CThing::Alloc inline (S_FRAMEPROC, Mod 0373 debug\thing.obj), so the body
//   is in the class, engine/CThing.h FABLE_RETAIL_CTHING_ALLOC_INCLASS (add-only). Retail expands the class operator new 0x004C7380 (not inline in
//   FableWin.pdb) into it, so the COMDAT comes from operator new's TU: the owner row 0x004C7380 defines the opt-in and takes Alloc's address (nf88
//   scaffolding helper); this thin row compiles that translation unit with no code of its own (Option S thin row).
#include "../src/compiled/00/4c/CThing_operatornew_004c7380.cpp"