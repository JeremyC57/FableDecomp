// NPlayerGui::CDraw2DText::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated non-virtual deleting destructor: the implicit destructor (out of line, 0x00443140), then operator delete when bit 0 is set
// Leaf: ??_GCDraw2DText@NPlayerGui@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443BB0, 30 bytes, `ret 4`; unreferenced in retail (like its siblings 0x00442960 / 0x00442D30).
//   Was the stand-in `struct T` member ?VecDel@T@@QAEPAXI@Z calling ?Dtor_00443140@T@@QAEXXZ (family len30 x22, template 00412b00).
// Identity: its one call relocates to 0x00443140, ~CDraw2DText (FableWin ??1CDraw2DText@NPlayerGui@@QAE@XZ), which the CDraw2DText
//   deleter 0x00444D70 also calls; FableWin.pdb ??_GCDraw2DText@NPlayerGui@@QAEPAXI@Z (0x01A8C760, in the player_gui ??_G run). Non-virtual
//   (`QAE`): the class's destructor is the implicit non-virtual one. Ego_r.pdb has no ??_G names (one-PDB name, owner 2026-11-30).
// Shape (HP22, 2026-11-30, 0x00442D30's form): the TU instantiates CCountedPointer<CDraw2DText>::DeleteData (retail 0x00444D70), whose
//   `delete static_cast<T*>(data)` makes VC7.1 emit this ??_G COMDAT; the implicit destructor stays an out-of-line call in both.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDraw2DText.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDraw2DText>::DeleteData(void*);   // 0x00444D70
