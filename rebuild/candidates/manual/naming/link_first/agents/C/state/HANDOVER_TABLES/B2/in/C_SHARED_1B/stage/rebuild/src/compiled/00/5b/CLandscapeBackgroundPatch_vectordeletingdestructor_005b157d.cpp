// std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> >::`scalar deleting destructor'(unsigned int)
// Leaf: ??_G?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B157D, thiscall, `ret 4`; size-optimised unit; nothing in Fable.exe refers to it.
// Name: FableWin.pdb and Ego_d.pdb. Callee: CWideString::~CWideString 0x0099B510 on the string at +4.
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }
typedef std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> > Value;
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeleteObject(Value* object) { delete object; }
}
