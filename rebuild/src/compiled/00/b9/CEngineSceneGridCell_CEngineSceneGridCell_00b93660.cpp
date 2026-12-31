// CEngineSceneGridCell::~CEngineSceneGridCell() -- clear the cell's primitive list, then destroy the two group-primitive handles (last first): each notifies its primitive when it held the last reference and releases it
// Leaf: ??1CEngineSceneGridCell@@QAE@XZ
// Name fix (PLAN3 S2_CPL, Ego_r.pdb + FableWin.pdb ?ClearPrimitiveList@CEngineInternalPrimitiveBase@@SIXPAV1@@Z, as 0x00B94B50 binds it):
//   0x00B8FEE0 is the static __fastcall member CEngineInternalPrimitiveBase::ClearPrimitiveList, declared by engine/CEngineInternalPrimitiveBase.h under FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLEARPRIMITIVELIST (was a forward declaration and a free-function stand-in) (same code: ecx = the first primitive).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B93660, length 118 bytes (+ int3 padding).
// Callees: ClearPrimitiveList(CEngineInternalPrimitiveBase*) @ 0x00B8FEE0 (__fastcall, the first primitive in ecx),
// virtual slot 3 (last-handle notification, the handle as argument) and slot 1 (destroy) of the persistent primitive,
// CBaseClass::~CBaseClass @ 0x0099A2E0 per handle. Vtable 0x0122F598 = CEnginePrimitiveHandle.
// Layout: the PDB CEngineSceneGridCell (engine/CEngineSceneGridCell.h) with the landed CEnginePrimitiveHandle model; the handle
// destructor matches the retail CEnginePrimitiveHandle deleting destructor @ 0x0041C500: vtable store, `if
// (Data.GetRefCount() == 1) Data->OnLastHandleReleased(this)` through a NULL-SAFE count accessor (`m_p ? count : 0`: the
// pointer lands in eax and is copied to ecx; testing `Data.m_p && Data->m_refCount` loads ecx directly and rotates the loop), `Data = 0` (CIVCountedPointer release plus the unconditional
// store), then the member CIVCountedPointer's own inline release.
// Shape: the cell is not polymorphic (no vtable store of its own); the array is destroyed by an inlined counted loop from
// the end (`sub esi,8`, `dec ebx ; jne`); the zero lives in edi, so the second release's pointer is the known zero
// (`mov ecx,edi`) with its null test kept.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_OCCLUSION
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONGROUP
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLEARPRIMITIVELIST
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR

#include "engine/CEngineSceneGridCell.h"

CEngineSceneGridCell::~CEngineSceneGridCell()
{
    CEngineInternalPrimitiveBase::ClearPrimitiveList(FirstPrimitive);
}