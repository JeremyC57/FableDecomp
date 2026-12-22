// CAmbientTrigger::GetHandleTable(CAmbientSource* source) -- the sound event manager of the source's bank (context +4 -> +0x38); `this` is not used
// Leaf: ?GetHandleTable@CAmbientTrigger@@QAEPAVCHandleTable@@PAVCAmbientSource@@@Z
// Naming (NE3, 2026-12-22): was CRegion::SetMiniMapRegionExitTextOffsetY, a propagated manifest label. The landed callers 0x00C624C0, 0x00C62460 and 0x00C62530 spell
//   it so (libpk/CAmbientTrigger.h). The twin of CPKVoiceHandle::GetEventManager 0x00C61CF0. Descriptive (libpk: no PDB, no RTTI).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C62440, thiscall `ret 4`: mov eax,[esp+4] ; push eax ; call 0x00C623F0 ; mov ecx,[eax+4] ; mov eax,[ecx+38h].
#define FABLE_RETAIL_AMBIENT_TRIGGER_SCHEDULE
#include "libpk/CAmbientTrigger.h"
#include "libpk/CGridCursor.h"

CHandleTable* CAmbientTrigger::GetHandleTable(CAmbientSource* source)
{
    return reinterpret_cast<CHandleTable*>(GetContext(source)->Holder->Listener);
}
