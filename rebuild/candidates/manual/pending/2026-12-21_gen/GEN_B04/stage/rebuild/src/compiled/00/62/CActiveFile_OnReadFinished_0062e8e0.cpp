// CActiveFile::OnReadFinished @ 0062e8e0
// Leaf: ?dtor_0062e8e0@@YIXPAUCActiveFile@@@Z
// Name: dtor_0062e8e0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
struct CActiveFile;

void __fastcall base_0x62e2b0(CActiveFile* self);   // 0x62e2b0
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

struct CActiveFile {
    void* field0;
};

void __fastcall dtor_0062e8e0(CActiveFile* self);

void __fastcall dtor_0062e8e0(CActiveFile* self)
{
    base_0x62e2b0(self);
    void* p = *(void**)self;   // esi = [esi] ; reload from this
    if (p) {
        free(p);
    }
}