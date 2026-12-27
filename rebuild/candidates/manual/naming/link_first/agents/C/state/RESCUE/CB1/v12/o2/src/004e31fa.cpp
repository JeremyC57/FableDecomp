// CMultiStaticMeshDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CMultiStaticMeshDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E31FA, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004E1516.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x0124265C (RTTI .?AVCMultiStaticMeshDef@@).
// Constructor and deleting destructor 0x004E3210 (with the destructor expanded) are the compiler's own; their rows are this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
#include "engine/CMultiStaticMeshEntryDef.h"
#pragma optimize("s", on)
#include "engine/CMultiStaticMeshDef.h"

CDefClassBase* FABLE_FASTCALL CMultiStaticMeshDef::Alloc()
{
    return new CMultiStaticMeshDef;
}
