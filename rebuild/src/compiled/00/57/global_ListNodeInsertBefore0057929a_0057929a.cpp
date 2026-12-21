// std::list<CSliderAnimator>::insert(iterator, CSliderAnimator const&) -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ?insert@?$list@VCSliderAnimator@@V?$allocator@VCSliderAnimator@@@std@@@std@@QAE?AU?$_List_iterator@VCSliderAnimator@@U?$_Nonconst_traits@VCSliderAnimator@@@std@@@2@U32@ABVCSliderAnimator@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057929A, 37 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_LIST_1; best evidence, one source): the retail caller(s) 0x0057953E (std::list<CSliderAnimator>::push_front) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding (row-local model)).
//   Support: binder model row-local (0x0057953E is the same list's push_front); CSliderAnimator is an Ego_r.pdb type (28 bytes, engine/CSliderAnimator.h), the slider animations of the UI list it belongs to.
//   Was the stand-in spelling ?ListNode_InsertBefore_0057929a@@YGPAPAUInsertNode_0057929a@@PAPAU1@PAU1@K@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_LIST
#include "engine/CSliderAnimator.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)

template std::_List_iterator<CSliderAnimator, std::_Nonconst_traits<CSliderAnimator> > std::list<CSliderAnimator, std::allocator<CSliderAnimator> >::insert(std::_List_iterator<CSliderAnimator, std::_Nonconst_traits<CSliderAnimator> >, CSliderAnimator const&);
