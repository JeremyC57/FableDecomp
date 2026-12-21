struct CActiveFile {
// Leaf: ?dtor_00441670@@YIXPAUCActiveFile@@@Z
// Name: dtor_00441670 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
    void* p; // +0x0
    void* q; // +0x4
};

extern void __fastcall CActiveFile_Base_OnReadFinished(CActiveFile* self);
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

void __fastcall dtor_00441670(CActiveFile* self)
{
    CActiveFile_Base_OnReadFinished(self);
    void* buf = self->p;
    if (buf)
        free(buf);
}