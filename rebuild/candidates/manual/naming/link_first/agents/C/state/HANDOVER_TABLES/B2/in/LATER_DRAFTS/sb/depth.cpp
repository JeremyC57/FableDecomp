// CLoadMessage::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GCLoadMessage@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C30A90, thiscall, `ret 4`; nothing in Fable.exe refers to it.
// Name: descriptive; libpk stands in no PDB. CLoadMessage is the record of the load log (libpk/CLoadMessageList.h); its text stands at +4.
// Callee: CLoadMessage::~CLoadMessage 0x00C309E0, out of line.
#include "libpk/CLoadMessageList.h"
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
#pragma inline_depth(0)
void DeleteObject(CLoadMessage* object) { delete object; }
#pragma inline_depth()
}
