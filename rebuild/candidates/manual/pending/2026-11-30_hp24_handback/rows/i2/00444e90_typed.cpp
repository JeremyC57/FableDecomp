// NPlayerGui::CDrawMiniMap::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00443CF0), then operator delete when bit 0 is set
// Leaf: ??_GCDrawMiniMap@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444E90, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00442F00 / 0x00443010).
//   Was the stand-in ?VecDel@T@@QAEPAXI@Z calling the row-local stand-in ?Dtor_00443cf0@T@@QAEXXZ (no reloc_bindings line).
// Identity: its one call relocates to 0x00443CF0, ~CDrawMiniMap (Ego_r / FableWin), which the deleter 0x00445350 also calls; FableWin.pdb
//   ??_GCDrawMiniMap@NPlayerGui@@QAEPAXI@Z (0x01A8C0A0, in the player_gui ??_G run). Non-virtual (`QAE`). Ego_r.pdb has no ??_G names (one PDB,
//   owner 2026-11-30).
// Shape (HP24, 2026-11-30, 0x00442F00's form): the TU instantiates CCountedPointer<CDrawMiniMap>::DeleteData (retail 0x00445350), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor stays an out-of-line call in both.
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
#include "engine/CDrawMiniMap.h"   // HP24 alternative: the existing TYPED_PASS26 class
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawMiniMap>::DeleteData(void*);   // 0x00445350
