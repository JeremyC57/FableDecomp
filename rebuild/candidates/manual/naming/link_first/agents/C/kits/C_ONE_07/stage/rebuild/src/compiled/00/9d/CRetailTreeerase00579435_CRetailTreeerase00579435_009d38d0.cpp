// Leaf: ??1CRetailTree_erase00579435@@QAE@XZ
// CRetailTree_erase00579435::~CRetailTree_erase00579435() -- std::map/set destructor: erase all nodes through 0x00579435, reset the head, free it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D38D0, oracle length 66 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je F ; mov eax,[esi] ; mov ecx,[eax+4] ; push ecx ; mov ecx,esi ; call Erase ; (re-read head) mov [eax+8],eax ; mov dword ptr [edx+4],0 ; mov [eax+0Ch],eax ; mov dword ptr [esi+4],0 ; F: mov esi,[esi] ; test esi,esi ; je R ; push esi ; call free ; add esp,4 ; R: pop esi ; ret
// Destructor of the retail red-black tree {head, size}: when the tree holds nodes the recursive
// erase @ 0x00579435 (a __fastcall member taking the root, head->parent) frees them, then the
// head's left/parent/right are reset through `head` re-read per store and size is zeroed; finally
// the head node itself is released with free @ 0x00BFEA14 (null-checked). Only the erase callee
// distinguishes the instantiations, so the class is named by it. One of 108 bodies.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CCHARSTRING_ULONG_CLEAR_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
// Fable.exe's own ~_Rb_tree of this map (0x0057988C) is size code; its body is STLport's.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template <> inline std::_Rb_tree<CCharString, std::pair<const CCharString, unsigned long>, std::_Select1st<std::pair<const CCharString, unsigned long> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, unsigned long> > >::~_Rb_tree() { clear(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

struct CRetailTree_erase00579435 {
    std::map<CCharString, unsigned long> Tree;      // {head, size}; its destructor calls _M_erase 0x00579435
    ~CRetailTree_erase00579435();
};

CRetailTree_erase00579435::~CRetailTree_erase00579435()
{
}
