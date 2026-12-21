// CActiveFile::OnReadFinished @ 0070ba70
// Leaf: ?dtor_0070ba70@@YIXPAUCActiveFile@@@Z
// Name: dtor_0070ba70 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
struct CActiveFile;

extern "C" void __fastcall CActiveFile_base_0x70ba00(CActiveFile* self);
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

struct CActiveFile {
    void* m_ptr; // offset 0
};

void __fastcall dtor_0070ba70(CActiveFile* self)
{
    CActiveFile_base_0x70ba00(self);
    void* p = self->m_ptr;
    if (p != 0)
        free(p);
}