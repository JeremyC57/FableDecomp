// CActiveFile::OnReadFinished @ 004ba590
// Leaf: ?dtor_004ba590@@YIXPAUCActiveFile@@@Z
// Name: dtor_004ba590 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 004ba550 agree_pdb list<class CQuestManager::CBoast, class std::allocator<class CQuest.
struct CActiveFile;

// base-class read-complete handler (thiscall, this in ecx), base 0x4b8c00
void __fastcall BaseReadDone(CActiveFile* self);
// free cdecl helper, free 0xbfea14
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

struct CActiveFile {
    void* firstMember;
};

void __fastcall dtor_004ba590(CActiveFile* self)
{
    BaseReadDone(self);
    void* p = self->firstMember;
    if (p != 0)
        free(p);
}