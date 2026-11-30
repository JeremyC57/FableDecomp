// NPlayerGui::CDrawMeleeActionButtonEffects::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x004420D0), then operator delete when bit 0 is set
// Leaf: ??_GCDrawMeleeActionButtonEffects@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443010, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00442DA0 / 0x00442F00).
//   Was the stand-in CLandscapeBackgroundPatch::vector_deleting_destructor (descriptive) calling ~CDrawMeleeActionButtonEffects through a
//   bodiless local declaration (reloc_bindings witness 0x00443010).
// Identity: its one call relocates to 0x004420D0, ~CDrawMeleeActionButtonEffects (FableWin), which the deleter 0x00443AA0 also calls; FableWin.pdb
//   ??_GCDrawMeleeActionButtonEffects@NPlayerGui@@QAEPAXI@Z (0x01A8C6A0, in the player_gui ??_G run). Non-virtual (`QAE`). Ego_r.pdb has no ??_G
//   names (one PDB, owner 2026-11-30).
// Shape (HP24, 2026-11-30, 0x00442F00's form): the TU instantiates CCountedPointer<CDrawMeleeActionButtonEffects>::DeleteData (retail 0x00443AA0),
//   whose `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor stays an out-of-line call in both.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawMeleeActionButtonEffects.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawMeleeActionButtonEffects>::DeleteData(void*);   // 0x00443AA0
