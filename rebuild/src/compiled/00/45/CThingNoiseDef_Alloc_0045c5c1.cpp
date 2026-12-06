// CThingNoiseDef::Alloc() -- the def factory: new CThingNoiseDef (operator new 0x00BFEA1A, 0xA4 bytes), then a tail jump to the compiler-generated default constructor 0x00455EF0
// Leaf: ?Alloc@CThingNoiseDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045C5C1, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingNoiseDef@@SIPAVCDefClassBase@@XZ;
//   push 0xA4 = sizeof(CThingNoiseDef) (header assert).
// Option S unit (as the landed rows 0x00455EF0 ??0CThingNoiseDef and 0x0045C5DA ??_G): CThingNoiseDef's def TU is the landed row 0x0045C5F6
//   (~CThingNoiseDef), whose one source already defines this Alloc (`return new CThingNoiseDef;` over engine/CThingNoiseDef.h). A separate
//   Alloc text would be a second strong ?Alloc@CThingNoiseDef (AUTH30 R3), so this row is the thin include of that unit with no code of its
//   own; the unit object's Alloc grades against this address on the Leaf above.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CThingNoiseDef's default ctor compiler-generated. With agent DEF5's run
//   runs/thingnoise_implicit the unit defines FABLE_RETAIL_CTHINGNOISEDEF_IMPLICIT_CTOR (engine/CThingNoiseDef.h declares no ctor), so this
//   Alloc reaches the implicit ctor's COMDAT 0x00455EF0; land this row after that run (its bytes are the same either way).
#include "../src/compiled/00/45/CThingNoiseDef_CThingNoiseDef_0045c5f6.cpp"