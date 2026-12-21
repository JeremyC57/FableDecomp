// CActiveFile::OnReadFinished @ 007a3c80
// Leaf: ?dtor_007a3c80@@YIXPAUCActiveFile@@@Z
// Name: dtor_007a3c80 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.

struct CActiveFile {
    void* field0;
};

// base-class method (this-only), at 0x7a3910
void __fastcall BaseReadDone_007a3910(CActiveFile* self);

// free cdecl helper at 0xbfea14
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

void __fastcall dtor_007a3c80(CActiveFile* self)
{
    BaseReadDone_007a3910(self);
    void* p = self->field0;
    if (p)
        free(p);
}