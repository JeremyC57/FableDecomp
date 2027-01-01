"""mkdel.py : 0040ec50 and 0053e880 as the compiler's own deleting destructors"""
import os
K=os.environ['L']+'/kit_C_STRONG_1'; C='rebuild/src/compiled/00/'
def put(p,t): p=K+'/st/'+C+p; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write(t)
put('53/CLandscapeBackgroundPatch_vectordeletingdestructor_0053e880.cpp','''// std::list<long>::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0042AB73, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$list@JV?$allocator@J@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053E880, 30 bytes, thiscall, `ret 4`. Non-virtual form; compiler-generated.
// Name: FableWin.pdb 0x02287680 has this spelling; one PDB set is enough. The row lies in ui_menu_entry.obj (0x0053E3C0..0x0053E8B0 CMenuEntry) behind
//   the same function of list<CActionParam*> 0x0053E860, and the landed ~CMenuEntry 0x0053E4E0 writes it too: it deletes a list<long>.
// Callees: ??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ 0x0042AB73, operator delete 0x00BFE9BC. Nothing in Fable.exe refers to this copy
//   (~CMenuEntry has the `delete` expanded).
// Was ?VecDel@T@@QAEPAXI@Z, a member of a local struct T.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace std { template<> _List_base<long, allocator<long> >::~_List_base(); }   // 0x0042AB73
typedef std::list<long> TSelf;
namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
''')
put('40/CLandscapeBackgroundPatch_vectordeletingdestructor_0040ec50.cpp','''// CWideString::`scalar deleting destructor'(unsigned int flags) -- ~CWideString 0x0099B510, then operator delete when bit 0 of the flags is set; returns this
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
''')
