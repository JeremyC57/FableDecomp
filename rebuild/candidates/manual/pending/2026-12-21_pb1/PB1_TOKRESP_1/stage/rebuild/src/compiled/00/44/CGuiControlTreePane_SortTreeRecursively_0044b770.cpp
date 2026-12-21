// Circular doubly-linked list clear (mislabelled `SortTreeRecursively` in the manifest).
// Leaf: ?clear@CModeList@@QAEXXZ
// Name fix (PB1, kit PB1_TOKRESP_1): self respelt by token rename from the shared stand-in ?Clear@List@@QAEXXZ to
//   ?clear@CModeList@@QAEXXZ, the spelling the landed caller 0x006345C0 already binds here (descriptive, one source: caller binding; no PDB,
//   map or header name). Rename-only: the object is bit-identical apart from the symbol name.
// __fastcall this=ecx. this+0 = sentinel node; node[0]=next, node[4]=prev.
// The head re-reads are faithful: the free helper may alias, so the loop test reloads it.
struct Node { Node* next; Node* prev; };
struct CModeList { Node* head; void clear(); };
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
void CModeList::clear() {
    Node* n = this->head->next;
    while (n != this->head) {
        Node* cur = n;
        n = n->next;
        free(cur);
    }
    this->head->next = this->head;
    this->head->prev = this->head;
}