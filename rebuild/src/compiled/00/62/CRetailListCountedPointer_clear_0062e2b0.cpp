// Leaf: ?clear_0062e2b0@CRetailList_CountedPointer@@QAEXXZ
// Name: clear_0062e2b0 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (clear) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_List_base::clear; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?clear@CRetailList_CountedPointer@@QAEXXZ was a shared catalog label, also
//   defined at 0x00441140, 0x005356A0, 0x00719280, 0x0073E6A0, 0x007A3910. Callers resolve through the alias table: they keep their spelling (?base_0x62e2b0@@YIXPAUCActiveFile@@@Z; ?base_helper@@YIXPAUCActiveFile@@@Z; ?clear@CStrikeEventList@@QAEXXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body is an instance of _List_base<T>::clear (masked bytes equal to its named rows); T not determinable.
//   The class token CRetailList_CountedPointer is a pre-existing stand-in, kept because renaming it would move other symbols.
// CRetailList_CountedPointer::clear() -- release every node's CCountedPointer (count block destroy + delete at zero), free the node, re-link the head to itself
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062E2B0, oracle length 89 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; mov ebx,ecx ; mov eax,[ebx] ; push edi ; mov edi,[eax] ; cmp edi,eax ; je E ; push ebp ; push esi ; xor ebp,ebp ; L: mov esi,edi ; mov eax,[esi+0xc] ; cmp eax,ebp ; mov edi,[edi] ; je F ; dec dword ptr [eax] ; mov eax,[esi+0xc] ; cmp [eax],ebp ; jne F ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+0xc] ; push eax ; call operator delete ; add esp,4 ; F: push esi ; mov [esi+0x8],ebp ; mov [esi+0xc],ebp ; call free ; mov eax,[ebx] ; add esp,4 ; cmp edi,eax ; jne L ; pop esi ; pop ebp ; E: mov eax,[ebx] ; mov [eax],eax ; mov ebx,[ebx] ; mov [ebx+4],ebx ; pop ebx ; ret
// Retail std::list::clear for CCountedPointer values: walks from head->next to the head,
// remembering each node's successor, runs the inlined CCountedPointer destructor (decrement the
// count block; at zero call its destroy function @ slot +4 with the object in ecx and delete the
// block through the flag-tested operator delete @ 0x00BFE9BC; then null both fields), frees
// the node (free @ 0x00BFEA14) and finally links the head to itself. The head is re-read from
// `this` on every iteration (retail reloads [ebx]). One of 14 bodies of this shape.
extern "C" void __cdecl free(void* block);

struct SCountBlock {
    long m_references;                     // +0
    void (__fastcall* m_pfnDestroy)(void*);// +4
    void* m_pObject;                       // +8
};

struct CCountedPointer {
    void* m_pObject;                       // +0
    SCountBlock* m_pCount;                 // +4
    ~CCountedPointer()
    {
        if (m_pCount) {
            --m_pCount->m_references;
            if (m_pCount->m_references == 0) {
                m_pCount->m_pfnDestroy(m_pCount->m_pObject);
                delete m_pCount;
            }
        }
        m_pObject = 0;
        m_pCount = 0;
    }
};

struct CRetailList_CountedPointer {
    struct node {
        node* next;                        // +0
        node* prev;                        // +4
        CCountedPointer value;             // +0x8
    };
    node* head;
    void clear_0062e2b0();
};

void CRetailList_CountedPointer::clear_0062e2b0()
{
    node* n = head->next;
    while (n != head) {
        node* victim = n;                  // retail advances the cursor first, then destroys the old node
        n = n->next;
        victim->value.~CCountedPointer();
        free(victim);
    }
    head->next = head;
    head->prev = head;
}