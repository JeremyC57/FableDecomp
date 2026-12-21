// CActiveFile::OnReadFinished @ 0062e820
// Leaf: ?dtor_0062e820@@YIXPAUCActiveFile@@@Z
// Name: dtor_0062e820 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
struct CActiveFile;

void __fastcall base_helper(CActiveFile* self);       // 0x62e2b0, ecx=this
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

struct CActiveFile {
    void* m0;   // [this+0]
};

void __fastcall dtor_0062e820(CActiveFile* self)
{
    base_helper(self);
    void* p = self->m0;
    if (p)
        free(p);
}