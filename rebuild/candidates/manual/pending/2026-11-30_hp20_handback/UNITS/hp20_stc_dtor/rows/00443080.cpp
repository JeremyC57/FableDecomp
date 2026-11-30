// NPlayerGui::CDrawSpiritTargetingCursor::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00442190), then operator delete when bit 0 is set
// Leaf: ??_GCDrawSpiritTargetingCursor@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443080, 30 bytes, __thiscall `ret 4`; unreferenced in retail (like its siblings 0x00442CC0 /
//   0x00442D50 / 0x00442E60 / 0x00443010 / 0x004430F0). Was the stand-in
//   CLandscapeBackgroundPatch::CLandscapeBackgroundPatch_vector_deleting_destructor (label _global), with a qualified call of the
//   bodiless ~CDrawSpiritTargetingCursor (NF450).
// Identity: its one call relocates to 0x00442190 (reloc_identity.check; the table line ??1CDrawSpiritTargetingCursor -> 0x00442190 is
//   witnessed by this row), the landed ~CDrawSpiritTargetingCursor ??1CDrawSpiritTargetingCursor@NPlayerGui@@QAE@XZ, which the
//   CDrawSpiritTargetingCursor deleter 0x00443B00 also calls; FableWin.pdb ??_GCDrawSpiritTargetingCursor@NPlayerGui@@QAEPAXI@Z
//   (0x01A8C720; in the player_gui ??_G run whose order retail keeps: MeleeActionButtonEffects 0x00443010 (FableWin 0x01A8C6A0) <
//   SpiritTargetingCursor 0x00443080 (0x01A8C720) < 2DText 0x00443BB0 (0x01A8C760)). Non-virtual (`QAE`): the class's destructor is
//   the implicit non-virtual one. Ego_r.pdb has no ??_G names (one-PDB name, owner 2026-11-30).
// Shape: the TU instantiates CCountedPointer<CDrawSpiritTargetingCursor>::DeleteData (retail 0x00443B00, stored by Reset 0x00444C20),
//   whose `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor is large, so it stays an
//   out-of-line call in both.
// HP20 (2026-11-30, the hp19_dsu_dtor form of 0x00442CC0): on the shared headers (CDrawBase IMPLICIT_DTOR + HANDLES,
//   engine/NPlayerGui_CDrawSpiritTargetingCursor.h).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawSpiritTargetingCursor.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawSpiritTargetingCursor>::DeleteData(void*);   // 0x00443B00
