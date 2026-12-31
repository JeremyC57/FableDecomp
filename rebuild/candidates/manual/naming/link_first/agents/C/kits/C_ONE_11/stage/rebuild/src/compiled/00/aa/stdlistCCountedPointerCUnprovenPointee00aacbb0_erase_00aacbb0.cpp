// std::list<CCountedPointer<CUnprovenPointee_00aacbb0> >::erase(iterator position) -- STLport single-node erase: unlink the node, release its counted pointer (deleter + count block freed at zero) and clear it, free the node, return the iterator to the following node
// Leaf: ?erase@?$list@V?$CCountedPointer@VCActiveSound@CSoundEmitterLH@@@@V?$allocator@V?$CCountedPointer@VCActiveSound@CSoundEmitterLH@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCActiveSound@CSoundEmitterLH@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCActiveSound@CSoundEmitterLH@@@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AACBB0, 85 bytes, thiscall, `ret 8` (hidden iterator result + the iterator by value).
// Callees: the count block's __fastcall DeleteFunc (`call [Info+4]`, Data in ecx), operator delete 0x00BFE9BC (the block),
//   free 0x00BFEA14 (the node allocator's deallocate).
// The element is the active sound of CSoundEmitterLH: the only caller is CSoundEmitterLH::RemoveInactiveSounds 0x00AABCA0, on its list at +0x14.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#include "engine/C3DVector.h"
#include "engine/CSoundEmitterLH.h"

typedef std::list<CCountedPointer<CSoundEmitterLH::CActiveSound> > TActiveSoundList;
template TActiveSoundList::iterator TActiveSoundList::erase(TActiveSoundList::iterator);
