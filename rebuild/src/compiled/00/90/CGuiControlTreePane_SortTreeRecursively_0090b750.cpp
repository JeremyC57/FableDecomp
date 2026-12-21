#include "rebuild_abi.h"
// Leaf: ?dtor_0090b750@@YIXPAUTreeList@@@Z
// Name: dtor_0090b750 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_List_base::~_List_base; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z was a shared catalog label, also
//   defined at 0x00436900, 0x0044B970, 0x0048CA00, 0x0048CA60, 0x004C3550, 0x004CC220 and 34 more. Callers resolve through the alias table: they keep their spelling (?Invoke_0090b750@AutoTinyThunkTarget@@QAEXXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 0090b7d0 agree_pdb list<struct LHNetworkLib::DatagrammPacket *, class std::allocator<s.

// Target: 0x00436900  CGuiControlTreePane::SortTreeRecursively
// __fastcall (modeled as __fastcall this-only), void return.
//
// `this` [+0x0] holds a pointer to a circular list sentinel/head node.
// Each node: [+0x0] = next, [+0x4] = prev. The routine walks head->next
// deleting every node until it loops back to the head, resets the head to
// the empty (self-referential) state, then frees the head node itself.
// Callee 0x7c8114 is operator delete.

class TreeNode
{ public:
    TreeNode* next;   // +0x0
    TreeNode* prev;   // +0x4
};

struct TreeList
{
    TreeNode* head;   // +0x0
};

extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

void FABLE_FASTCALL dtor_0090b750(TreeList* thisptr)
{
    TreeNode* head = thisptr->head;   // mov eax,[edi]
    TreeNode* cur = head->next;       // mov esi,[eax]
    while (cur != thisptr->head)      // cmp esi,eax / je ; loop: cmp esi,[edi] / jne
    {
        TreeNode* n = cur;            // mov eax,esi
        cur = cur->next;              // mov esi,[esi]
        free(n);    // push eax / call
    }

    thisptr->head->next = thisptr->head;   // mov eax,[edi] / mov [eax],eax
    thisptr->head->prev = thisptr->head;   // mov eax,[edi] / mov [eax+4],eax

    TreeNode* h = thisptr->head;      // mov edi,[edi]
    if (h != 0)                       // test edi,edi / je
    {
        free(h);    // push edi / call
    }
}