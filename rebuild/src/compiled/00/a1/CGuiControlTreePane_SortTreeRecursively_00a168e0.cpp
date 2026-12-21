// Circular doubly-linked list clear (mislabelled `SortTreeRecursively` in the manifest).
// Leaf: ?clear_00a168e0@List@@QAEXXZ
// Name: clear_00a168e0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (clear) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::clear; later evidence replaces it.
//   The body is an instance of _List_base<T>::clear (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00a16cb0 agree_pdb list<struct std::pair<long, class CNavigatorBase const *>, class st.
//   The class token List is a pre-existing stand-in, kept because renaming it would move other symbols.
// __fastcall this=ecx. this+0 = sentinel node; node[0]=next, node[4]=prev.
// The head re-reads are faithful: the free helper may alias, so the loop test reloads it.
struct Node { Node* next; Node* prev; };
struct List { Node* head; void clear_00a168e0(); };
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
void List::clear_00a168e0() {
    Node* n = this->head->next;
    while (n != this->head) {
        Node* cur = n;
        n = n->next;
        free(cur);
    }
    this->head->next = this->head;
    this->head->prev = this->head;
}