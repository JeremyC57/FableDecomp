// std::back_insert_iterator<vector<unsigned char>>::operator=(const unsigned char& value) -- STLport back inserter assignment: push the byte onto the container and return the iterator
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E98C0, length 59 bytes (`ret 4`, returns `this`).
// Label correction: the catalog's "Vector_PushBackByte" is STLport `back_insert_iterator<vector<unsigned char> >::operator=`
//   (`this` holds the container pointer at +0; the byte vector is the 12-byte STLport vector) -- the same push_back the
//   STLport `__copy` 0x009E9900 inlines for the CMemoryFile byte buffers. No direct callers (an out-of-line COMDAT copy).
// Callees: vector<unsigned char>::_M_insert_overflow @ 0x00485B6C (landed; POD grow with the __true_type tag).
// Shape: STLport 4.x `container->push_back(value); return *this;` with push_back inline: the null-tested placement byte
//   store and `inc dword ptr [ecx+4]`, else `_M_insert_overflow(finish, x, __true_type(), 1, true)` with the empty tag
//   homed in the `value` reference's own slot (re-read for the push right after).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009e98c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??4?$back_insert_iterator@V?$vector@EV?$allocator@E@std@@@std@@@std@@QAEAAV01@ABE@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

namespace std {
typedef back_insert_iterator<vector<unsigned char> > ByteInserter;
template ByteInserter& ByteInserter::operator=(const unsigned char&);
}
