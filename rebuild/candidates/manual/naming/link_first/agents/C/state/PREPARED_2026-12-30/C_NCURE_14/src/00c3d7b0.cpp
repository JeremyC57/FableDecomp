// CCodaListener::~CCodaListener() -- the listener's destructor: own vtable, the update mask reset to "everything dirty" (0x80000000), then the CCodaObject base destructor
// Leaf: ??1CCodaListener@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D7B0, 18 bytes (+ int3 padding), thiscall, tail jump:
//   `mov [ecx],offset vtable 0x012B5A80 ; mov [ecx+48h],80000000h ; jmp 0x00C4CF40`.
// Identity: GameCODA SDK 2.10 (CODAApi.lib; no PDB) ??1CCodaListener@@UAE@XZ: the destructor of the 0x4C-byte objects CCodaContext::Create
//   0x00C3DFD0 builds as its listener array (NAME_FIXES_QUEUE land1115gb). engine/CCodaListener.h: m_ffUpdate +0x48.
// wfb1 (2026-12-01): was the free stand-in fn_00c3d7b0 on a row-local model that typed the vtable address as a number.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE       // the class table has one slot, the destructor
#define FABLE_RETAIL_CCODALISTENER_LIFETIME      // the default constructor
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW   // 0x00C3D9A0 frees the array with CodaFree 0x00C3C370
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

CCodaListener::~CCodaListener()
{
    m_ffUpdate = 0x80000000;
}

namespace {
// Fidelity: scaffolding, not retail. Slot 0 of the class table is the vector deleting destructor 0x00C3D9A0 (CCodaContext::Create 0x00C3DFD0 builds
// a listener array); VC7.1 emits that form only in a unit with an array new of the class, else the scalar form.
// Never called, and static: it leaves no function in the object.
static CCodaListener* CreateListeners(unsigned int count) { return new CCodaListener[count]; }
}
