// CAudioResources::`scalar deleting destructor'(unsigned int) -- the pick-any copy that `delete` of the non-virtual-dtor CAudioResources emits: ~CAudioResources (0x00C1C230), then operator delete when bit 0 is set
// Leaf: ??_GCAudioResources@@QAEPAXI@Z
// Name (run ares, R-NFB20-2 (b), 2026-12-09; was the stand-in ?VecDel@T@@QAEPAXI@Z calling ?Dtor_00c1c230@T@@QAEXXZ): unreferenced in retail
//   (no E8/E9 or absolute reference); its only callee is ~CAudioResources 0x00C1C230. The deleting destructor the compiler emits for
//   `delete` of a class whose destructor is not virtual (as ??_GCSoundEventManager@@QAEPAXI@Z 0x00C09810); ~CSoundEventManager 0x00C13470
//   emits it as a COMDAT (symeq: evidence/SYMEQ.txt). Not a vtable slot (0x012B3290 has the one slot 0x00C1C110).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C135B0, 30 bytes (`ret 4`).
#define FABLE_RETAIL_CAUDIORESOURCES_DTOR
#include "libpk/CAudioResources.h"

void Kill_00c135b0(CAudioResources* resources)   // forces the scalar deleting destructor into the object; not part of the retail body
{
    delete resources;
}
