#pragma optimize("s",on)
// Leaf: ?dtor_0045185f@@YIXPAUCActiveFile@@@Z
// Name: dtor_0045185f is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 004518b7 agree_std _Rb_tree<unsigned long, struct std::pair<unsigned long const, long>.
struct CActiveFile {
    void* buf;
};

extern void __fastcall CActiveFile_Notify(CActiveFile* self);
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

void __fastcall dtor_0045185f(CActiveFile* self)
{
    CActiveFile_Notify(self);
    void* p = self->buf;
    if (p)
        free(p);
}