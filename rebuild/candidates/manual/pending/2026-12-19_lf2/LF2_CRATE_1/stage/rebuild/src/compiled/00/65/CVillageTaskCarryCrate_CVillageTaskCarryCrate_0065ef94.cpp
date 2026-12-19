// CVillageTaskCarryCrate::CVillageTaskCarryCrate(CThing& crateStack, bool pickup, long priority) -- village task base, empty creature
//   pointer, crate-stack pointer set from the argument, pickup flag and priority
// Leaf: ??0CVillageTaskCarryCrate@@QAE@AAVCThing@@_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EF94, 64 bytes, `ret 0Ch` (size-mode unit: pass-through `push dword ptr [esp+0Ch]`).
// Respell + port (kit LF2_CRATE_1, from the Codex pass 33 respell unit, 2026-12-14): was ??0CVillageTaskCarryCrate@@QAE@PAVCThing@@_NJ@Z
//   on a local polymorphic model; FableWin.pdb + Ego_d spell ??0CVillageTaskCarryCrate@@QAE@AAVCThing@@_NJ@Z (the stack by reference).
//   Now engine/CVillageTaskCarryCrate.h on CThing.h / CIntelligentPointer.h. Callees (PDB spellings, already bound): ??0CBaseObject@@IAE@XZ
//   0x0099A380, CBaseIntelligentPointer ctor 0x00A01B10, ??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z 0x004A96F0; tables
//   CVillageTaskCarryCrate 0x0125A950, ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@ 0x01237F1C.
// Flags: /O2 /Oy /W3
// Inline-budget: size optimization covers the task family. Restore speed for the 30-byte const pointer destructor.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"

CVillageTaskCarryCrate::CVillageTaskCarryCrate(CThing& stack, bool pickup, long priority)
    : PCrateStack(&stack), Pickup(pickup), Priority(priority)
{
}
#pragma optimize("", on)
