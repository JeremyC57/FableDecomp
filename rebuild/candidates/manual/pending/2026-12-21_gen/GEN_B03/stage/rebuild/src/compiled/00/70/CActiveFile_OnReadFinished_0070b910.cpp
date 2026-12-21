// CActiveFile::OnReadFinished @ 0x0070b910
// Leaf: ?dtor_0070b910@@YIXPAUCActiveFile@@@Z
// Name: dtor_0070b910 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
// shape: base thiscall call, then reload this->f0, if nonzero pass to cdecl free fn.

struct CActiveFile {
    void *f0;
};

// base function at 0x70b8a0 (thiscall, this only)
void __fastcall CActiveFile_base(CActiveFile *self);

// cdecl free function at 0x4f3104, one pointer arg
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

void __fastcall dtor_0070b910(CActiveFile *self)
{
    CActiveFile_base(self);
    void *p = self->f0;
    if (p)
        free(p);
}