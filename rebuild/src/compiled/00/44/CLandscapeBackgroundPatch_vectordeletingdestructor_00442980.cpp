// NPlayerGui::CDrawStamina::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00441870), then operator delete when bit 0 is set
// Leaf: ??_GCDrawStamina@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00442980, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00442960 / 0x00442CC0 /
//   0x00442D50 / 0x00442E60 / 0x00443010 / 0x004430F0). Was the stand-in global __fastcall
//   CLandscapeBackgroundPatch_vector_deleting_destructor (self ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z).
// Identity: its one call relocates to 0x00441870 (reloc_identity.check), the landed ~CDrawStamina (??1CDrawStamina@NPlayerGui@@QAE@XZ,
//   Ego_r + FableWin), which the CDrawStamina deleter 0x00443520 also calls; FableWin.pdb ??_GCDrawStamina@NPlayerGui@@QAEPAXI@Z
//   (0x01A8BFE0, second of the player_gui ??_G run after CDrawHealth 0x01A8BFA0, as retail 0x00442960 < 0x00442980). Non-virtual
//   (`QAE`): the class's destructor is the implicit non-virtual one. Ego_r.pdb has no ??_G names (one-PDB name, owner 2026-11-30).
// Shape: the TU instantiates CCountedPointer<CDrawStamina>::DeleteData (retail 0x00443520, stored by Reset 0x004440C0), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor is large, so it stays an out-of-line
//   call in both.
// HP20 (2026-11-30, the hp19_dsu_dtor form of 0x00442CC0): on the shared headers (CDrawBase IMPLICIT_DTOR + HANDLES,
//   engine/NPlayerGui_CDrawStamina.h); was a local stand-in class with a global __fastcall stand-in destructor call.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace NParticleEngine { class CParticleEmitter; }          // the header names it without a declaration (no landed includer)
#include "engine/NPlayerGui_CDrawStamina.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawStamina>::DeleteData(void*);   // 0x00443520
