// CHeroLogBook::~CHeroLogBook() -- the implicit member destruction of the hero log book: the per-category log-entry map +0x10, then the given-quest vector +0x00
// Leaf: ??1CHeroLogBook@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0048D7C0, length 103 bytes.
// Name: Ego_r.pdb 0x00496A20 (release\player.obj) / FableWin.pdb 0x01AD5F30 ??1CHeroLogBook@@QAE@XZ. Callers: the scalar deleting destructor 0x0048D870 (FableWin.pdb
//   ??_GCHeroLogBook@@QAEPAXI@Z) and CCountedPointer<CHeroLogBook>::DeleteData 0x0048D890. Was the stand-in ??1CKeyedDefStringTable@@QAE@XZ.
// Callees: the map's _Rb_tree::_M_erase(root) @ 0x0047C6A0, std::__destroy_aux<CQuestDesc*> @ 0x0047C800 (__fastcall: first in ecx, last in edx, the __false_type
//   by reference on the stack), free @ 0x00BFEA14 (the tree header, the vector's block).
// Shape: an empty body over engine/CHeroLogBook.h. Members die in reverse order (tree, then vector); STLport `clear()` = `if (count) { _M_erase(root); leftmost =
//   header; root = 0; rightmost = header; count = 0; }`, the header re-read for every store; both blocks are freed only when non-null; the tag temporary sits in the
//   high byte of the `push ecx` frame word.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL
#define FABLE_RETAIL_CHEROLOGBOOK_GIVENQUESTS
#include "engine/CHeroLogBook.h"

CHeroLogBook::~CHeroLogBook()
{
}
