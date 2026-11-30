// NPlayerGui::CDrawMiniMap::~CDrawMiniMap() -- implicit destructor: destroy RegionExits (each region name's CCharString), the embedded CMiniMapDisplay (out of line), then CDrawBase's primitive-handle vector
// Leaf: ??1CDrawMiniMap@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443CF0, 115 bytes, plain `ret` (thiscall). Callers: the CCountedPointer<CDrawMiniMap> deleter 0x00445350
//   (stored by Reset 0x00445400, which CPlayerGui::CPlayerGui 0x0043B570 calls at 0x0043BE79 on the `new` (0x160 bytes) + ctor 0x0064E83F into
//   CPlayerGui +0x160) and the unreferenced `scalar deleting destructor' 0x00444E90.
// Callees: ~CCharString 0x0099EAE0 (element +0xC of RegionExits), free 0x00BFEA14 (STLport allocator), ~CMiniMapDisplay 0x00442610 (MiniMap +0x28,
//   called directly), the handles' virtual destructor (slot 0, called with 0).
// Names: Ego_r.pdb (0x00451860) and FableWin.pdb (0x01A8CA80) ??1CDrawMiniMap@NPlayerGui@@QAE@XZ (HP20 NAME_FIXES). Was the made-up free fastcall
//   ?ClearPrimitiveHandles@@YIXPAVCMiniMapDisplay@@@Z over a padded local record (the catalog's CMiniMapDisplay::ClearPrimitiveHandles label is
//   the propagated name of 0x00A46D90's body), with stand-in callees ElemA_dtor / Sub28_clear.
// Layout (engine/CDrawMiniMap.h FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26, Ego_r members, sizeof 0x160 asserted): CDrawBase::PrimitiveHandles +0x1C, MiniMap +0x28,
//   RegionExits (vector<pair<C3DVector, CCharString> >, 16-byte elements) +0x154.
// Shape (HP24, 2026-11-30, 0x00441EE0's form): no class declares a destructor, so VC7.1 emits the compiler-generated destructor (no vtable
//   store, as retail) out of line for CCountedPointer<CDrawMiniMap>::DeleteData, which alone is instantiated to make the TU emit it (R499-3b).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "fable_string.h"
#include "engine/CDrawMiniMap.h"   // the existing TYPED_PASS26 class (RHP24-2)
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawMiniMap>::DeleteData(void*);   // 0x00445350
