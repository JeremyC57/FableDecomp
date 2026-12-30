// Leaf: ?_M_erase@?$_Rb_tree@_KU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@U?$_Select1st@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@@Z
// CTreeOwner_00824870::FreeTree(SNode*) -- recursive free of a child-linked (+0xc) / sibling-linked (+0x8) node list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00824870, oracle length 51 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
// Retail bytes:  push ebx ; push esi ; mov esi,[esp+0Ch] ; test esi,esi ; mov ebx,ecx ; je E ; push edi ; L: mov eax,[esi+0xc] ; push eax ; mov ecx,ebx ; call FreeTree ; mov edi,[esi+0x8] ; push esi ; call free ; add esp,4 ; test edi,edi ; mov esi,edi ; jne L ; pop edi ; E: pop esi ; pop ebx ; ret 4
// Walks a sibling list: recurses into each node's child list at +0xc, remembers the sibling at
// +0x8, frees the node (free @ 0x00BFEA14) and continues with the sibling. `this` is only
// needed for the recursive call. The manifest label (`LTextTreeWalkThrough::BuildTreeArray`) is
// propagated; the owner is named descriptively. One of 26 bodies of this shape.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptedMapBrush.h"

typedef std::pair<unsigned __int64 const, CScriptedMapBrush::CThingPosAndOrientation> TThingToMove;
template void std::_Rb_tree<unsigned __int64, TThingToMove, std::_Select1st<TThingToMove>, std::less<unsigned __int64>, std::allocator<TThingToMove> >::_M_erase(std::_Rb_tree_node<TThingToMove>*);
