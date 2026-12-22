#pragma optimize("s",on)
// Leaf: ?clear_0042a1e3@List@@QAEXXZ
// Name: clear_0042a1e3 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (clear) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_List_base::clear; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Clear@List@@QAEXXZ was a shared catalog label, also
//   defined at 0x0042A168, 0x004DA3E7, 0x0056CAD0, 0x0057F58E, 0x00592BA7, 0x00592CCD and 29 more. Callers resolve through the alias table: they keep their spelling (?clear@list_T_0042ac25@std@@QAEXXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body is an instance of _List_base<T>::clear (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 0042a141 agree_std _List_base<class NUISystem::CActionParam *, class std::allocator<cl.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): caller spelling is a made-up class (list_T_<addr>): cheaper edit (generated / descriptive self). Evidence seen: -.
//   The class token List is a pre-existing stand-in, kept because renaming it would move other symbols.
// Circular doubly-linked list clear (mislabelled `SortTreeRecursively` in the manifest).
// __fastcall this=ecx. this+0 = sentinel node; node[0]=next, node[4]=prev.
// The head re-reads are faithful: the free helper may alias, so the loop test reloads it.
struct Node { Node* next; Node* prev; };
struct List { Node* head; void clear_0042a1e3(); };
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
void List::clear_0042a1e3() {
    Node* n = this->head->next;
    while (n != this->head) {
        Node* cur = n;
        n = n->next;
        free(cur);
    }
    this->head->next = this->head;
    this->head->prev = this->head;
}