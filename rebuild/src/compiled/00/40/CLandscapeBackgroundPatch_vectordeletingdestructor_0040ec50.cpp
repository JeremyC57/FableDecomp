// CWideString::`scalar deleting destructor'(unsigned int flags) -- ~CWideString 0x0099B510, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCWideString@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040EC50, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable); compiler-generated.
// Name: FableWin.pdb 0x01879DB0 has this spelling; one PDB set is enough. Its caller NScript::CVFishingCompetitionScript::GenerateSignText 0x00E7FD50
//   (call 0x00E7FFF4) destroys the strings of its vector with it.
// Callees: ??1CWideString@@QAE@XZ 0x0099B510, operator delete 0x00BFE9BC.
// Was ?VecDel@T@@QAEPAXI@Z, a member of a local struct T.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
namespace {
void EmitDeletingDestructor(CWideString* p)
{
    p->~CWideString();
}
}
