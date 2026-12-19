// CCountedPointer<CEngineSceneGrid>::DeleteData(void* data) -- the counted pointer's deleter: `delete static_cast<CEngineSceneGrid*>(data)` through the virtual (scalar deleting) destructor
// Leaf: ?DeleteData@?$CCountedPointer@VCEngineSceneGrid@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B94F90, 11 bytes: test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret (polymorphic T).
// Name (LF3 link-first, 2026-12-19): FableWin.pdb ?DeleteData@?$CCountedPointer@VCEngineSceneGrid@@@@SIXPAX@Z (static __fastcall; one PDB name set, used as proven);
//   the landed caller 0x00B94540 (Info = new CCPPointerInfo(1, DeleteData, Data)) binds this spelling here; same form as the landed
//   CCountedPointer<CFontDataBank>::DeleteData 0x009E2960. Was the shared stand-in ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z (17 rows).
class CEngineSceneGrid { public: virtual ~CEngineSceneGrid(); };   // no shared header: only the polymorphic root the deleter needs (vtable slot 0)
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CEngineSceneGrid>::DeleteData(void*);
