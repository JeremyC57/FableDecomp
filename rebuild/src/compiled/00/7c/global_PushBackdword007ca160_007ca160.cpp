// CArray<CDefIndex>::push_back(const CDefIndex& x) -- append a def index (the inline STLport push_back; growth through _M_insert_overflow)
// Leaf: ?push_back@?$CArray@VCDefIndex@@@@QAEXABVCDefIndex@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CA160, 50 bytes, thiscall `ret 4`.
// NF562 (2026-12-01, F560-6 target): was the placeholder ?PushBack_dword_007ca160@CRetailVector_dword@@QAEXABJ@Z on a row-local long vector
//   with an InsertGrow stand-in. Identity: Ego_r.pdb / FableWin.pdb ?push_back@?$CArray@VCDefIndex@@@@QAEXABVCDefIndex@@@Z (Ego_r 0x0075FD30);
//   the agree_pdb caller CTCCreatureGeneratorCreator::FrameUpdate 0x007C99F0 calls 0x007CA160 right after its CArray<CDefPointer<..> >::push_back
//   0x007CA350, where Ego_r 0x007C86E0 and FableWin 0x02721F70 call ?push_back@?$CArray@VCDefIndex@@@@ (evidence/identity/callseq_007c99f0.txt);
//   that caller's landed object already binds this spelling at 0x007CA160.
// Form: engine/CArray.h (the PASS22 complete-declarations branch, as the landed 0x00AD8720: push_back forwards to the STLport
//   vector::push_back, which VC7.1 expands) + engine/CDefIndex.h, explicit instantiation; FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY keeps
//   vector<CDefIndex>::_M_insert_overflow (0x004E8C1A, tabled from 0x004E8AF4) out of this object (with its body visible the object gains a
//   pick-any copy that reads NEQ at 0x004E8C1A, leaf=y reach=y; declaration only, the leaf is unchanged).
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "engine/CDefIndex.h"
#include "engine/CArray.h"

template void CArray<CDefIndex>::push_back(const CDefIndex&);
