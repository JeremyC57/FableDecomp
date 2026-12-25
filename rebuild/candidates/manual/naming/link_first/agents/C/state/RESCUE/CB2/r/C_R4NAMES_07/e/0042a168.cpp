// public: void __thiscall std::_List_base<long, std::allocator<long>>::clear(void)
// Leaf: ?clear@?$_List_base@JV?$allocator@J@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042A168.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#pragma optimize("s",on)
namespace std { template <class T0, class T1> class _List_base; }
namespace std { template <class T0> class allocator; }
// Leaf: ?Clear@List@@QAEXXZ
// Circular doubly-linked list clear (mislabelled `SortTreeRecursively` in the manifest).
// __fastcall this=ecx. this+0 = sentinel node; node[0]=next, node[4]=prev.
// The head re-reads are faithful: the free helper may alias, so the loop test reloads it.
struct Node { Node* next; Node* prev; };
// Scaffolding: the row's container model, spelled as the instance that Fable.exe calls.
namespace std {
template <> class _List_base<long, std::allocator<long> > { public: Node* head; void clear(); };
}
typedef std::_List_base<long, std::allocator<long> > List;
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
void List::clear() {
    Node* n = this->head->next;
    while (n != this->head) {
        Node* cur = n;
        n = n->next;
        free(cur);
    }
    this->head->next = this->head;
    this->head->prev = this->head;
}
