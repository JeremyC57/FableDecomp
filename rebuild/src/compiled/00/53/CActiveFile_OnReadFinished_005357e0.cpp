// std::_List_base<CCountedPointer<NUISystem::CAction> >::~_List_base() -- STLport 4.6 _list.h: clear() (out of line), then free the sentinel
// node (allocator<T>::deallocate: `if (p) free(p)`)
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005357E0, 25 bytes, thiscall; speed copy (`add esp,4` after free): the linker kept a /O2 TU's copy.
// Identity: called only by NUISystem::CList::~CList (0x0053B89A / 0x0053B8B2) on PActionsOnInactive / PActionsOnSelected (Ego_r.pdb
//   members: std::list<CCountedPointer<NUISystem::CAction> >*), as `p->~list(); operator delete(p)`: STLport's `~list() { }` is
//   expanded there and the base destructor is called (the NF239 layering: retail 0x0042B6D2 ~list<CComponent*> is a 5-byte
//   `jmp ~_List_base`). Its callee 0x005356A0 is this list's _List_base::clear (bound ?clear@?$_List_base@V?$CCountedPointer@VCAction..
//   witness 0x005408F0). STLport has no PDB copy: descriptive-by-library.
// Was: the wrong-module stand-in ?OnReadFinished@@YIXPAUCActiveFile@@@Z (catalog CActiveFile::OnReadFinished / StdList_Dtor_005357e0).
// Model: the shared STLport list (clear declared only: FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE) by explicit instantiation; speed TU.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
namespace NUISystem { class CAction; }
template std::_List_base<CCountedPointer<NUISystem::CAction>, std::allocator<CCountedPointer<NUISystem::CAction> > >::~_List_base();
