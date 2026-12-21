// Leaf: ?Construct_00451303@@YIPAPAXPAPAXPAX1@Z
// Name: Construct_00451303 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Construct) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_Rb_tree_base::_Rb_tree_base; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?CList_AllocateNode@@YIPAPAXPAPAXPAX1@Z was a shared catalog label, also
//   defined at 0x00CD283C. Callers resolve through the alias table: they keep their spelling (?CList_AllocateNode@@YGXK@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body is an instance of _Rb_tree_base<T>::_Rb_tree_base (masked bytes equal to its named rows); T not determinable.
#pragma optimize("s",on)
#include <cstdlib>

void** __fastcall Construct_00451303(
    void** outNode,
    void* unusedRegisterArgument,
    void* unusedStackArgument)
{
    (void)unusedRegisterArgument;
    (void)unusedStackArgument;
    *(unsigned long*)outNode &= 0;
    *outNode = std::malloc(0x14);
    return outNode;
}