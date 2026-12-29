// Leaf: ??0CHitLocationDef@@QAE@XZ
// CHitLocationDef::CHitLocationDef() -- CParentDefClassBase(), this vtable, then the embedded
// CPhysicalPrimitiveInit member zeroed by its inline constructor.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004585E0, length 26 bytes.
// Callees: CParentDefClassBase::CParentDefClassBase @ 0x00430370. Vtable 0x01234B54 = CHitLocationDef
// (rtti-vtables.tsv); the manifest label "CCarriedReadableDef" is propagated and rejected.
// PDB CHitLocationDef: PhysicalPrimitive (CPhysicalPrimitiveInit, 8 bytes) at +0x40 behind a 0x3D-byte
// CParentDefClassBase; the retail base is 0x39 bytes packed (its CDefString is 4 bytes shorter), so the 4-aligned member
// sits at +0x3C / +0x40. The vtable store precedes the zero stores (`and dword ptr,0` = size TU) because
// the zeroed words belong to an embedded member object with an inline constructor.
// Layout: the shared engine/CHitLocationDef.h over the retail def chain (FABLE_RETAIL_DEF_CLASS_BASE: vtable 0x01230CBC, 0x39 bytes packed;
//   ctor 0x00430370, ~CParentDefClassBase 0x00430300). PhysicalPrimitive holds one CCountedPointer (8 bytes); the vtable's deleting destructor
//   0x0045887F therefore calls ReleaseData 0x0044F3B2 on +0x3C. The size mode stands before the class, whose mode the deleting destructor takes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CPHYSICALPRIMITIVEINIT_INLINE_CTOR_DTOR
#define FABLE_RETAIL_CHITLOCATIONDEF_IMPLICIT_DTOR
#include "engine/CParentDefClassBase.h"
#include "engine/CPhysicalPrimitiveInit.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CHitLocationDef.h"

CHitLocationDef::CHitLocationDef()
    : CParentDefClassBase(), PhysicalPrimitive()
{
}
