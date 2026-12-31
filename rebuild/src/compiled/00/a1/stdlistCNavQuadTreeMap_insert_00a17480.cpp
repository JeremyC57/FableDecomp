// std::list<CNavQuadTreeMap>::insert(iterator) -- (label propagated; really an STLport list<SEntry>::insert(iterator where)) insert a default-constructed 0x20-byte entry before `where` and return the new node's iterator
// Leaf: ?insert@?$list@VCNavQuadTreeMap@@V?$allocator@VCNavQuadTreeMap@@@std@@@std@@QAE?AU?$_List_iterator@VCNavQuadTreeMap@@U?$_Nonconst_traits@VCNavQuadTreeMap@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A17480, 139 bytes (incl. padding).
// Callees: CCharString::CCharString() 0x0099E4B0, malloc 0x00BFEA0E, entry copy constructor 0x00A16960,
//          CCharString::~CCharString 0x0099EAE0, operator delete 0x00BFE9BC.
//
// Shape: the manifest label is wrong (not in any vtable, `ret 8` with the result in eax = hidden
// iterator pointer plus one argument). The body is STLport `list<T>::insert(where)` =
// `insert(where, T())`: the temporary T (a counted pointer at +0/+4, five plain words, a CCharString
// at +0x1C) is default-constructed (immediate zero stores for the counted pointer, the string's
// out-of-line default constructor), the node (0x28 bytes = next, prev, T) comes from malloc, T is
// placement-copied into it (the null test on `&node->m_data` is the placement new; T's copy
// constructor 0x00A16960 is out of line), the node is linked before `where`, the iterator is stored
// through the hidden pointer, and the temporary is destroyed: string first, then the inline counted
// pointer release (the `--count; if (count == 0)` re-read form).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT_NOINLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#include "engine/CNavQuadTreeMap.h"
#include "stlport/fable_containers.h"

template std::list<CNavQuadTreeMap>::iterator std::list<CNavQuadTreeMap>::insert(std::list<CNavQuadTreeMap>::iterator);
