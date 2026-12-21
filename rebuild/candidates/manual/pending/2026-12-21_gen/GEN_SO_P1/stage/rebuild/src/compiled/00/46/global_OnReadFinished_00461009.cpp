#include "rebuild_abi.h"
// Leaf: ?FreeStorage_00461009@@YIXPAUCActiveFile@@@Z
// Name: FreeStorage_00461009 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (FreeStorage) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=CPersistTraits::~CPersistTraits|_Rb_tree_base::~_Rb_tree_base|_Vector_base::_M_clear|_Vector_base::~_Vector_base; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z was a shared catalog label, also
//   defined at 0x004405D0, 0x00440CB0, 0x00440D40, 0x00450DAB, 0x00451763, 0x004517A4 and 37 more. Callers resolve through the alias table: they keep their spelling (?_M_clear@CMusicSetEntryVector@@QAEXXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body equals several template members (CPersistTraits::~CPersistTraits, _Rb_tree_base::~_Rb_tree_base, _Vector_base::_M_clear, _Vector_base::~_Vector_base; * = matched only through descriptive rows); the member and
//   its T are not determinable.

// 0x00461009  CActiveFile::OnReadFinished (14 bytes)
// Loads this+0x00, and if non-null, passes it to a global free-like callee.
// __fastcall accessor modeled as free __fastcall(objptr).

struct CActiveFile
{
    void* ptr; // +0x00
};

// relocation-masked engine callee (operator delete / free-like)
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14 MSVCR71 free (import thunk)

void __fastcall FreeStorage_00461009(CActiveFile* thisptr)
{
    void* p = thisptr->ptr;   // mov eax,[ecx]
    if (p != 0)               // test eax,eax / je
    {
        free(p); // push eax / call ; pop ecx
    }
}