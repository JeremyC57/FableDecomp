#include "rebuild_abi.h"
// Leaf: ?FreeStorage_00460ea7@@YIXPAUCActiveFile@@@Z
// Name: FreeStorage_00460ea7 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (FreeStorage) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=CPersistTraits::~CPersistTraits|_Rb_tree_base::~_Rb_tree_base|_Vector_base::_M_clear|_Vector_base::~_Vector_base; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z was a shared catalog label, also
//   defined at 0x004405D0, 0x00440CB0, 0x00440D40, 0x00450DAB, 0x00451763, 0x004517A4 and 37 more. Callers resolve through the alias table: they keep their spelling (?_M_clear@CMusicEntryVector@@QAEXXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body equals several template members (CPersistTraits::~CPersistTraits, _Rb_tree_base::~_Rb_tree_base, _Vector_base::_M_clear, _Vector_base::~_Vector_base; * = matched only through descriptive rows); the member and
//   its T are not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00460d22 agree_std vector<class CAtmosBankEntry, class std::allocator<class CAtmosBank.

// 0x00460ea7 CActiveFile::OnReadFinished (14 bytes)
// Loads this->m_ptr (this+0); if non-null, passes it to an engine
// callee (operator delete / free-style, cdecl with caller pop).
// mov eax,[ecx]; test eax,eax; je end; push eax; call rel32; pop ecx; ret

struct CActiveFile {
    void* m_ptr; // +0x00
};

extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

void __fastcall FreeStorage_00460ea7(CActiveFile* thisptr)
{
    void* p = thisptr->m_ptr;
    if (p != 0) {
        free(p);
    }
}