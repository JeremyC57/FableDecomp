// Leaf: ?dtor_0043fe80@T@@QAEXXZ
// Name: dtor_0043fe80 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Deque_base::~_Deque_base; later evidence replaces it.
//   The body is an instance of _Deque_base<T>::~_Deque_base (masked bytes equal to its named rows); T not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
// FreeBuffer — hand the buffer back to the owner, then release it through the engine
// free helper (0xbfea14). __fastcall this=ecx, no args. The second `this->m20` read is
// faithful: the member call may clear it.
struct T {
    char pad00[0x0c];
    void* mC;
    char pad10[0x0c];
    char* m1C;
    void* m20;
    void dtor_0043fe80();
    void Release_0043f560(void* a, void* b);
};
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
void T::dtor_0043fe80() {
    if (this->m20) {
        this->Release_0043f560(this->mC, this->m1C + 4);
        if (this->m20) free(this->m20);
    }
}