// CActiveFile::OnReadFinished @ 0x00567f80
// Leaf: ?dtor_00567f80@@YIXPAUCActiveFile@@@Z
// Name: dtor_00567f80 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
struct CActiveFile { void* m0; };

extern void __fastcall CActiveFile_FrameUpdate_566dc0(CActiveFile* self); // thiscall this->ecx, void
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

void __fastcall dtor_00567f80(CActiveFile* self)
{
    CActiveFile_FrameUpdate_566dc0(self);
    void* p = self->m0;
    if (p)
        free(p);
}