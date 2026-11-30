// NUISystem::CViewport::ClearHandle() -- release the viewport's engine primitive handle (telling the primitive when this was its last handle)
// Leaf: ?ClearHandle@CViewport@NUISystem@@UAEXXZ
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n27, R520-2 port_onto_header): defined on the real class of engine/NUISystem_CViewport.h
//   (Handle +0x15c; CViewport vtable 0x01249A5C slot 91, the Ego_r.pdb / FableWin.pdb spelling). The inline CEnginePrimitiveHandle::Clear()
//   of engine/CEnginePrimitiveHandle.h (FABLE_RETAIL_CENGINEPRIMITIVEHANDLE + FABLE_RETAIL_CIVCOUNTEDPOINTER: the last handle notifies the
//   primitive through slot 3, then Data.Reset(0)), the preamble of the landed 0x00BE2120. Was ?ClearHandle@CViewport@NUISystem@@QAEXXZ (a
//   local CViewport / CEnginePrimitiveHandle / CIVCountedPointer model).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CViewport.h"
namespace NUISystem {
void CViewport::ClearHandle()
{
    Handle.Clear();
}
}
