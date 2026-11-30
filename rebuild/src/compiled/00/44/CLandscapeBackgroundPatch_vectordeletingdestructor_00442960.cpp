// NPlayerGui::CDrawHealth::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00441800), then operator delete when bit 0 is set
// Leaf: ??_GCDrawHealth@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00442960, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00442980 / 0x00442CC0 /
//   0x00442D50 / 0x00442E60 / 0x00443010 / 0x004430F0). Was the stand-in `struct T` member ?VecDel@T@@QAEPAXI@Z calling
//   ?Dtor_00441800@T@@QAEXXZ (family len30 x22, template 00412b00).
// Identity: its one call relocates to 0x00441800 (reloc_identity.check), the landed ~CDrawHealth (??1CDrawHealth@NPlayerGui@@QAE@XZ,
//   FableWin), which the CDrawHealth deleter 0x00443500 also calls; FableWin.pdb ??_GCDrawHealth@NPlayerGui@@QAEPAXI@Z (0x01A8BFA0,
//   first of the player_gui ??_G run, before CDrawStamina 0x01A8BFE0, as retail 0x00442960 < 0x00442980). Non-virtual (`QAE`): the
//   class's destructor is the implicit non-virtual one. Ego_r.pdb has no ??_G names (one-PDB name, owner 2026-11-30).
// Shape: the TU instantiates CCountedPointer<CDrawHealth>::DeleteData (retail 0x00443500, stored by Reset 0x00444050), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor is large, so it stays an out-of-line
//   call in both.
// HP21 (2026-11-30, the hp20_stamina_dtor form of 0x00442980): on the shared headers (CDrawBase IMPLICIT_DTOR + HANDLES,
//   engine/NPlayerGui_CDrawHealth.h PASS28); was a local stand-in struct with a stand-in destructor call.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawHealth.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawHealth>::DeleteData(void*);   // 0x00443500
