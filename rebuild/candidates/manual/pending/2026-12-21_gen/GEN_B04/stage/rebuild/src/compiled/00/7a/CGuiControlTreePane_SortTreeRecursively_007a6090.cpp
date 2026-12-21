// Circular doubly-linked list clear (mislabelled `SortTreeRecursively` in the manifest).
// Leaf: ?clear_007a6090@List@@QAEXXZ
// Name: clear_007a6090 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (clear) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::clear; later evidence replaces it.
//   The body is an instance of _List_base<T>::clear (masked bytes equal to its named rows); T not determinable.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): PDB object order: fablewin:pos:??C?$CDefPointer@$$CBVCSpecialAbilitiesForcePushDataDef@@@@QBEPBVCSpecialAbilitiesForcePushDataDef@@XZ:size.
//   The class token List is a pre-existing stand-in, kept because renaming it would move other symbols.
// __fastcall this=ecx. this+0 = sentinel node; node[0]=next, node[4]=prev.
// The head re-reads are faithful: the free helper may alias, so the loop test reloads it.
struct Node { Node* next; Node* prev; };
struct List { Node* head; void clear_007a6090(); };
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
void List::clear_007a6090() {
    Node* n = this->head->next;
    while (n != this->head) {
        Node* cur = n;
        n = n->next;
        free(cur);
    }
    this->head->next = this->head;
    this->head->prev = this->head;
}