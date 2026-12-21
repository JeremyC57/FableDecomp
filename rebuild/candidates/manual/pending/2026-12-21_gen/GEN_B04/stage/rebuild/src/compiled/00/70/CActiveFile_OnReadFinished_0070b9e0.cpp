// CActiveFile::OnReadFinished @ 0x0070b9e0
// Leaf: ?dtor_0070b9e0@@YIXPAUCActiveFile@@@Z
// Name: dtor_0070b9e0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
// 56 8bf1 e8b8feffff 8b36 85f6 7409 56 e820304f00 83c404 5e c3
// push esi; mov esi,ecx; call base(0x70b8a0); mov esi,[esi]; test esi,esi;
// jz end; push esi; call free(0xbfea14); add esp,4; end: pop esi; ret

struct CActiveFile {
    void* buffer; // +0x00
};

// base @ 0x70b8a0, thiscall (this in ecx)
extern "C" void __fastcall CActiveFile_base_Cleanup(CActiveFile* self);

// free @ 0xbfea14, cdecl, one arg, add esp,4
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

void __fastcall dtor_0070b9e0(CActiveFile* self)
{
    CActiveFile_base_Cleanup(self);
    void* p = self->buffer;
    if (p)
        free(p);
}