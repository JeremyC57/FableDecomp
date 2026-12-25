// CVtable_012b4f74::ReportNoResources(void* owner) -- slot 3 of the libpk CODA buffer base: refuses with C_ERR_NORESOURCES (-9)
// Leaf: ?SetRemoteDesc@CSalBufferBase@@MAEHABU_CBUFFERDESC@@@Z
// Naming (R1, 2026-12-24): the self was ?ReportNoResources@CVtable_012b4f74@@UAEJPAX@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C4D0, 8 bytes, thiscall, `mov eax,0FFFFFFF7h ; ret 4`; slot 3 of the base vtable 0x012B4F74
//   (cell 0x012B4F80) and, not overridden, of the derived buffer vtable 0x012B4F84 (cell 0x012B4F90); int3 padding to 0x00C3C4E0.
// Name (descriptive; libpk/GameCODA fork, no PDB or RTTI): -9 is C_ERR_NORESOURCES in the landed CodaGetErrorString 0x00C3CBD0 table.
//   The one argument is the owner the callers pass (0x00C43EF3 / 0x00C43F33 push their own `this` before `call [eax+0Ch]`).
// Layout: as the landed SetupEventNotification 0x00C3C4E0 model (descriptor +0x10, flags +0x2C); this body reads neither.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"

int CSalBufferBase::SetRemoteDesc(const _CBUFFERDESC&)
{
    return -9;
}
