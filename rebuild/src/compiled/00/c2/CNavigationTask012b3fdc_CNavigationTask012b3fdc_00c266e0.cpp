// CPooledResource::CPooledResource() -- the libpk pooled stream resource's constructor: its vtable 0x012B3FDC, the handle, id,
// offset and tail words zeroed, the embedded voice parameters constructed (0x00C10A30 expanded inline), the state and flag shorts zeroed
// Leaf: ??0CPooledResource@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C266E0, 90 bytes. Caller: 0x00C12FE8 (`operator new(0x78)`, the only one).
// Identity (descriptive; libpk has no PDB or RTTI): the vtable 0x012B3FDC is the CPooledResource family table (libpk/CPooledResource.h
//   "Native012b3fdc", its ctor note "NativeC266E0"); the destructor 0x00C26550 stores the same table. Was the stand-in
//   CNavigationTask_012b3fdc (class named by its vtable) on a row-local model of the same layout.
// Callees: CSoundPlayParameterOverride::CSoundPlayParameterOverride @ 0x00C203A0 (the parameters' head object, best-guess name), and
//   CSoundPosition::CSoundPosition @ 0x00C20390 (the parameters' position at +0x30).
// Shape: the vtable store, the four zeroed words through the shared ebx zero (+0x0c/+0x10/+0x1c/+0x20 are not initialised), the
//   parameters at +0x24 through esi (head ctor, +0x1c/+0x20 zero, 1.0f at +0x24/+0x28 from eax, +0x2c zero, position ctor, the four
//   tail fields), then the two shorts -- the member order of libpk/CPooledResource.h and the inline CPKVoiceParams constructor.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPOOLEDRESOURCE_TABLE      // all twelve slots of 0x012B3FDC (kit C_PKTABLES_4; nine before)
#include "libpk/CPooledResource.h"

CPooledResource::CPooledResource()
    : m_handle(0), m_id(0), m_offset(0), m_tail(0), m_state(0), m_flag(0)
{
}
