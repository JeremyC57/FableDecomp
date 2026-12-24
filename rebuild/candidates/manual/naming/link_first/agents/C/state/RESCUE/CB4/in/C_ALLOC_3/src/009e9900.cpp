// std::__copy(const unsigned char* first, const unsigned char* last, back_insert_iterator<CArray<unsigned char> > result, const random_access_iterator_tag&, int*) -- STLport random-access copy of a byte range through a back inserter; returns the advanced inserter
// Leaf: ??$__copy@PBEV?$back_insert_iterator@V?$CArray@E@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$CArray@E@@@0@PBE0V10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E9900, length 93 bytes (`ret 10h`: last, the inserter, the tag, the Distance*).
// Identity: Ego_r.pdb and FableWin.pdb have back_insert_iterator<CArray<unsigned char> > for the same calls (their STL names the copy _Copy_impl); the
//   callers copy into CArray<unsigned char> buffers: CMemoryFile 0x009E97A2 / 0x009E9976 / 0x009E99A6 / 0x009E9A22 and CCachedFile::Copy 0x00A5B6FE.
// Callees: vector<unsigned char>::_M_insert_overflow @ 0x00485B6C (landed).
// Convention: /Gr algorithm TU -- `__fastcall` returning the iterator class through the hidden pointer in ecx, `first` in edx.
// Shape: STLport 4.x verbatim: `for (_Distance n = last - first; n > 0; --n) { *result = *first; ++first; ++result; }
//   return result;` -- the inserter's assignment is the inline push_back (null-tested byte store + `inc [finish]`, else the
//   overflow with the __true_type tag homed in the inserter's dead stack slot, the container held in edi); the counted loop
//   runs `dec ebx ; jne` and the result word is stored once at each exit.
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CArray.h"

template std::back_insert_iterator<CArray<unsigned char> > __fastcall std::__copy(const unsigned char*, const unsigned char*, std::back_insert_iterator<CArray<unsigned char> >,
    const std::random_access_iterator_tag&, int*);
