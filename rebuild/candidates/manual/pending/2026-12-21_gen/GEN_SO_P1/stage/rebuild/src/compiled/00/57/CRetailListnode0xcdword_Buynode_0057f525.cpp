// Leaf: ?create_node_0057f525@CRetailList_node0xc_dword@@QAEPAUSNode@1@ABJ@Z
// Name: create_node_0057f525 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (create_node) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_List_base::_M_create_node; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Buynode@CRetailList_node0xc_dword@@QAEPAUSNode@1@ABJ@Z was a shared catalog label, also
//   defined at 0x00592AD3. Callers resolve through the alias table: they keep their spelling (?AllocateInsertNode_0057fe01@@YGPAUInsertNode_0057fe01@@K@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body is an instance of _List_base<T>::_M_create_node (masked bytes equal to its named rows); T not determinable.
//   The class token CRetailList_node0xc_dword is a pre-existing stand-in, kept because renaming it would move other symbols.
#pragma optimize("s",on)
// CRetailList_node0xc_dword::Buynode(const long&) -- malloc a 0xc-byte node and placement-copy the dword value at +0x8
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F525, oracle length 26 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push 0xc ; call malloc ; pop ecx ; lea ecx,[eax+0x8] ; test ecx,ecx ; je S ; mov edx,[esp+4] ; mov edx,[edx] ; mov [ecx],edx ; S: ret 4
// Retail std::list node factory for a 4-byte scalar value: one malloc'd node (malloc @
// 0x00BFEA0E) whose value at +0x8 is placement-copied (hence the null test on the value
// address); the node (malloc's result, still in eax) is returned. `this` (the list) is unused.
// One of 10 bodies of this shape.
#include <new>
extern "C" void* __cdecl malloc(unsigned int size);

struct CRetailList_node0xc_dword {
    struct SNode {
        unsigned char _links[0x8];       // prev/next (and any further link) pointers
        long m_value;                      // +0x8
    };
    SNode* create_node_0057f525(const long& value);
};

CRetailList_node0xc_dword::SNode* CRetailList_node0xc_dword::create_node_0057f525(const long& value)
{
    SNode* node = (SNode*)malloc(sizeof(SNode));
    new (&node->m_value) long(value);
    return node;
}