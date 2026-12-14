// CRetailTreeIterator::Increment() -- red-black tree iterator operator++: successor node
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006EF790, oracle length 62 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; mov edx,[eax] ; mov ecx,[edx+0Ch] ; test ecx,ecx ; je P ; (descend left from the right child) ; mov [eax],ecx ; ret ; P: push esi ; mov esi,[edx+4] ; (climb while node is its parent's right) ; cmp [edx+0Ch],esi ; je K ; mov [eax],esi ; pop esi ; ret ; K: mov [eax],edx ; pop esi ; ret
// Dinkumware-shaped `_Inc` on the retail node {flag, parent, left, right, value}: a node with a
// right child goes to the leftmost node of that subtree; otherwise it climbs while it is its
// parent's right child and steps to that parent unless it already is the node's right child (the
// end() case). Returns `*this`. Byte-identical per instantiation; this is the copy at this
// address. One of 48 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006ef790 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@U?$_Const_traits@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@2@@std@@QAEAAU01@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThingCreatureBase;
namespace std {
typedef map<unsigned __int64,CThingCreatureBase*>::const_iterator AttackerIterator;
template AttackerIterator& AttackerIterator::operator++();
}
