// CSurfaceCompositor::~CSurfaceCompositor() -- release the compositor's counted render target, close a still-open render-state capture block, then the CBase root
// Leaf: ??1CSurfaceCompositor@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2E6C0, length 82 bytes, `jmp` tail. Caller: the scalar deleting destructor
// 0x00F39D10 (vtable 0x01301CF0 slot 0 = CSurfaceCompositor, rtti-vtables.tsv). The manifest label
// (_Dest_val<allocator<pair<CCharString const,CCountedPointer<C3DSkeletalMorphTarget>>>>) is propagated and wrong.
// Layout: Ego_r.pdb CSurfaceCompositor (0x30) -- the landed ctor 0x00F38990's model: CurrentBlend +4, StateCaptureBlock +8
// (CRenderStateCaptureBlock {bool Open}), WasRendering +9, DestSurface +0xc, CCountedPointer<CRenderTarget> RenderTarget +0x10,
// C2DBoxF OldWindow +0x18, LayerCount +0x28, AlphaTarget +0x2c.
// Callees: CCPPointerInfo::DeleteFunc through the block, operator delete @ 0x00BFE9BC (the block),
// CRenderStateManager::RestoreCaptureBlock @ 0x00A05840 on CRenderStateCaptureBlock::StateManager @ 0x013CB508, CBaseClass::~CBaseClass @ 0x0099A2E0.
// Shape: the class declares no destructor (no own vtable store); members go in reverse order -- RenderTarget, then the
// capture block's inline destructor (`if (Open) { Open = false; restore; }`) -- and the out-of-line root dtor is the tail.
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE_DTOR
#include "engine/CSurfaceCompositor.h"

// Not a retail function: the qualified call makes VC7.1 emit the implicit destructor.
template <class T> void DestroyObject(T* object) { object->T::~T(); }
template void DestroyObject(CSurfaceCompositor* object);
