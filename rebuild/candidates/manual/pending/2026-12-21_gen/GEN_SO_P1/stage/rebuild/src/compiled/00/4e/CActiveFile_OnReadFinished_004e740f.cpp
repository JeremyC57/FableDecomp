extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
// Leaf: ?FreeStorage_004e740f@@YIXPAUS@@@Z
// Name: FreeStorage_004e740f is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (FreeStorage) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=CPersistTraits::~CPersistTraits|_Rb_tree_base::~_Rb_tree_base|_Vector_base::_M_clear|_Vector_base::~_Vector_base; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?OnReadFinished@@YIXPAUS@@@Z was a shared catalog label, also
//   defined at 0x0045D175, 0x00478743, 0x004E70C1, 0x004E726B, 0x004E787C, 0x004E78E4 and 3 more. Callers resolve through the alias table: they keep their spelling (?_M_clear@CSkeletalMorphEntryVector@@QAEXXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body equals several template members (CPersistTraits::~CPersistTraits, _Rb_tree_base::~_Rb_tree_base, _Vector_base::_M_clear, _Vector_base::~_Vector_base; * = matched only through descriptive rows); the member and
//   its T are not determinable.
struct S { void* p; };
void __fastcall FreeStorage_004e740f(S* self)
{
    if (self->p)
        free(self->p);
}