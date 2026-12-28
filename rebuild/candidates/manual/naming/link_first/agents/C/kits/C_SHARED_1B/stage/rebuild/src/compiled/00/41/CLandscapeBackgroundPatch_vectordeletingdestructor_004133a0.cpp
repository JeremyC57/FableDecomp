// CCharString::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GCCharString@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004133A0, thiscall, `ret 4`; nothing in Fable.exe refers to it.
// Name: FableWin.pdb and Ego_d.pdb; it stands in self_symbols.tsv already. Twenty-one other functions have the same code with the same callee: deleting
//   destructors of classes that start with one string. The place decides here: between the first functions of CGame (0x00413200) and of the console
//   (0x00413480), in no class of its own.
// Callee: CCharString::~CCharString 0x0099EAE0.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeleteObject(CCharString* object) { delete object; }
}
