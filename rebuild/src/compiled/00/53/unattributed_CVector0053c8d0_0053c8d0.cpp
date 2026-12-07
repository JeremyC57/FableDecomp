// std::find(first, last, val) for std::list<NUISystem::CList*>::iterator -- STLport 4.6 _algobase.h find, forwarding to the input-iterator
// __find with the list iterator's category tag (by const reference)
// Leaf: ??$find@U?$_List_iterator@PAVCList@NUISystem@@U?$_Nonconst_traits@PAVCList@NUISystem@@@std@@@std@@PAVCList@NUISystem@@@std@@YI?AU?$_List_iterator@PAVCList@NUISystem@@U?$_Nonconst_traits@PAVCList@NUISystem@@@std@@@0@U10@0ABQAVCList@NUISystem@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053C8D0, 40 bytes, __fastcall (hidden result in ecx, &val in edx, first / last by value, `ret 8`);
//   size TU (the frame pointer is VC7.1's own /Os choice: the tag temporary is addressed `lea eax,[ebp+0Fh]`).
// Identity: its only callers are NUISystem::CList::Die 0x00536A8D and ~CList 0x0053B85E, both `find(GPreviousSelected.begin(),
//   GPreviousSelected.end(), this)` over NUISystem::CList::GPreviousSelected (0x013B8A98; Ego_r.pdb names its dynamic initializer,
//   FableWin.pdb ?GetPreviousSelected@CList@NUISystem@@SIAAV?$list@PAVCList@NUISystem@@... its type, std::list<NUISystem::CList*>);
//   its one callee is __find 0x00535F38 (call at 0x0053C8EC). STLport has no PDB copy (both PDBs are Dinkumware builds): the
//   spelling is the instantiation the callers prove (descriptive-by-library, as stdlist_popfront_0053c7d9.cpp).
// Was: the made-up range constructor ??0CVector_0053c8d0@@QAE@USIterator@@0@Z (catalog label CVector_0053c8d0, wrong module).
// Model: the shared STLport find (FABLE_RETAIL_STLP_FIND_INPUT, the 0x00563920 / 0x00531B40 precedent) by explicit instantiation.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem { class CList; }
template std::list<NUISystem::CList*>::iterator FABLE_FASTCALL std::find(std::list<NUISystem::CList*>::iterator,
                                                                         std::list<NUISystem::CList*>::iterator, NUISystem::CList* const&);
