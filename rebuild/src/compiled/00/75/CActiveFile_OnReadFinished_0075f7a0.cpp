// CActiveFile::OnReadFinished @ 0x0075f7a0
// Leaf: ?dtor_0075f7a0@@YIXPAUCActiveFile@@@Z
// Name: dtor_0075f7a0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 0075f660 agree_pdb list<class CCharString, class std::allocator<class CCharString>>.
extern "C" void __cdecl free(void*);

struct CActiveFile {
    void* buffer; // +0x00
};

// __fastcall helper at 0x0075f580
void __fastcall CActiveFile_Base_0075f580(CActiveFile* self);

void __fastcall dtor_0075f7a0(CActiveFile* self)
{
    CActiveFile_Base_0075f580(self);
    void* p = self->buffer;
    if (p)
        free(p);
}