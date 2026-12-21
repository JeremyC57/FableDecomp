#pragma optimize("s",on)
// Leaf: ?dtor_004e1bbb@@YIXPAUCActiveFile@@@Z
// Name: dtor_004e1bbb is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_List_base::~_List_base; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z was a shared catalog label, also
//   defined at 0x004405D0, 0x00440CB0, 0x00440D40, 0x00450DAB, 0x00451763, 0x004517A4 and 37 more. Callers resolve through the alias table: they keep their spelling (?DestructMember_004e1bbb@@YIXPAX@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
#include <stdlib.h>

struct CActiveFile {
    void* buffer;
};

extern void __fastcall CActiveFile_Helper_004dfb5e(CActiveFile* self);

void __fastcall dtor_004e1bbb(CActiveFile* self)
{
    CActiveFile_Helper_004dfb5e(self);
    void* p = self->buffer;
    if (p)
        free(p);
}