// NPlayerGui::CDrawPerceivers::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00441C20), then operator delete when bit 0 is set
// Leaf: ??_GCDrawPerceivers@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00442D30, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00442960 / 0x00442980 /
//   0x00442CC0 / 0x00442D50 / 0x00443010 / 0x004430F0). Was the stand-in `struct T` member ?VecDel@T@@QAEPAXI@Z calling
//   ?Dtor_00441c20@T@@QAEXXZ (family len30 x22, template 00412b00).
// Identity: its one call relocates to 0x00441C20 (reloc_identity.check), the landed ~CDrawPerceivers (??1CDrawPerceivers@NPlayerGui@@QAE@XZ,
//   FableWin), which the CDrawPerceivers deleter 0x00443820 also calls; FableWin.pdb ??_GCDrawPerceivers@NPlayerGui@@QAEPAXI@Z (0x01A8C360,
//   in the player_gui ??_G run). Non-virtual (`QAE`): the class's destructor is the implicit non-virtual one. Ego_r.pdb has no ??_G names
//   (one-PDB name, owner 2026-11-30).
// Shape: the TU instantiates CCountedPointer<CDrawPerceivers>::DeleteData (retail 0x00443820, stored by Reset 0x00444670), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor stays an out-of-line call in both.
// HP21 (2026-11-30, the hp20_stamina_dtor form of 0x00442980): on the shared headers (CDrawBase IMPLICIT_DTOR + HANDLES, the new
//   engine/NPlayerGui_CDrawPerceivers.h, the list's clear() out of line as 0x00441C20); was a local stand-in struct with a stand-in
//   destructor call.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawPerceivers>::DeleteData(void*);   // 0x00443820
