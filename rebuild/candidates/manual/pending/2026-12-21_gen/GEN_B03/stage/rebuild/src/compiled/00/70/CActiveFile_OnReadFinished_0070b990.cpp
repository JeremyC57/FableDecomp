// CActiveFile::OnReadFinished @ 0070b990
// Leaf: ?dtor_0070b990@@YIXPAUCActiveFile@@@Z
// Name: dtor_0070b990 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
// base_70b8a0(this); p = *this; if(p) free_bfea14(p);

struct CActiveFile;

extern "C" void __fastcall base_70b8a0(CActiveFile* self);
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

struct CActiveFile {
    void* ptr; // +0
};

void __fastcall dtor_0070b990(CActiveFile* self)
{
    base_70b8a0(self);
    void* p = *(void**)self;
    if (p)
        free(p);
}