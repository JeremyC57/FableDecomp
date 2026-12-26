// CPooledResource::~CPooledResource() -- the libpk pooled stream resource's destructor: nothing to release, so only the vtable
// 0x012B3FDC is re-installed (`mov dword ptr [ecx], offset vftable ; ret`)
// Leaf: ??1CPooledResource@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26550, 7 bytes. Caller: 0x00C267E0 (its landed binding ??1CPooledResource@@QAE@XZ).
// Identity (descriptive; libpk has no PDB or RTTI): the table it stores is the one the constructor 0x00C266E0 stores, the
//   CPooledResource family vtable (libpk/CPooledResource.h: "DestructorC26550 is NONvirtual"). Was a placeholder `struct T` row.
// Table (kit C_PKTABLES_4, 2026-12-25): the class has all twelve slots of 0x012B3FDC now (it had nine).
#define FABLE_RETAIL_CPOOLEDRESOURCE_TABLE
#include "libpk/CPooledResource.h"

CPooledResource::~CPooledResource()
{
}
