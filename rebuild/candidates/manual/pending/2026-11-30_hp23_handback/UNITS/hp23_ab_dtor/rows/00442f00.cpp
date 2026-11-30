// NPlayerGui::CDrawAbilityButtons::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00441EE0), then operator delete when bit 0 is set
// Leaf: ??_GCDrawAbilityButtons@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00442F00, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00442960 / 0x00442DA0).
//   Was the free fastcall stand-in CLandscapeBackgroundPatch_vector_deleting_destructor calling the stand-in
//   ?CLandscapeBackgroundPatch_dtor_00441ee0@@YIXPAVCLandscapeBackgroundPatch@@@Z (reloc_bindings witness 0x00442F00).
// Identity: its one call relocates to 0x00441EE0, ~CDrawAbilityButtons (Ego_r / FableWin), which the deleter 0x004439C0 also calls; FableWin.pdb
//   ??_GCDrawAbilityButtons@NPlayerGui@@QAEPAXI@Z (0x01A8C5A0, in the player_gui ??_G run). Non-virtual (`QAE`). Ego_r.pdb has no ??_G names (one PDB,
//   owner 2026-11-30).
// Shape (HP23, 2026-11-30, 0x00442DA0's form): the TU instantiates CCountedPointer<CDrawAbilityButtons>::DeleteData (retail 0x004439C0), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor stays an out-of-line call in both.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
enum EEngine2DLayer;   // DrawButton's parameter type (engine/CEnginePrimitive2DSprite.h defines it at global scope; 0x00645292's form)
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawAbilityButtons>::DeleteData(void*);   // 0x004439C0
