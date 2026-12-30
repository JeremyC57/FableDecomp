// the tree destructor of the map of two names to a count -- the nodes go through _M_erase, then the header
// Leaf: ??1?$_Rb_tree@U?$pair@VCCharString@@V1@@std@@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x44464bf0@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x44464bf0@@@std@@@2@U?$less@U?$pair@VCCharString@@V1@@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x44464bf0@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098D910, oracle length 66 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je F ; mov eax,[esi] ; mov ecx,[eax+4] ; push ecx ; mov ecx,esi ; call _M_erase ; (re-read head) mov [eax+8],eax ; mov dword ptr [edx+4],0 ; mov [eax+0Ch],eax ; mov dword ptr [esi+4],0 ; F: mov esi,[esi] ; test esi,esi ; je R ; push esi ; call free ; add esp,4 ; R: pop esi ; ret
// Destructor of the retail red-black tree {head, size}: when the tree holds nodes the recursive
// erase @ 0x0098D120 (a __fastcall member taking the root, head->parent) frees them, then the
// head's left/parent/right are reset through `head` re-read per store and size is zeroed; finally
// the head node itself is released with free @ 0x00BFEA14 (null-checked). Only the erase callee
// distinguishes the instantiations.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CInitialisedValue.h"
typedef std::pair<const std::pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> > TEntry;
typedef std::_Rb_tree<std::pair<CCharString, CCharString>, TEntry, std::_Select1st<TEntry>, std::less<std::pair<CCharString, CCharString> >, std::allocator<TEntry> > TTree;
template TTree::~_Rb_tree();
