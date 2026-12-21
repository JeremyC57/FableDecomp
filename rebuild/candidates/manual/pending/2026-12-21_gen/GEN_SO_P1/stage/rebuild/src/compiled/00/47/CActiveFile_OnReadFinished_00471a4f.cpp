#pragma optimize("s", on)
// Leaf: ?DestroyElements_00471a4f@@YIXPAUAutoTinyActiveFile@@@Z
// Name: DestroyElements_00471a4f is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (DestroyElements) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_Vector_base::_M_clear; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z was a shared catalog label, also
//   defined at 0x00473023, 0x00478469, 0x004786AC, 0x004940E3, 0x004DF907, 0x004DFA66 and 15 more. Callers resolve through the alias table: they keep their spelling (?_Tidy@CAnimationVector@@QAEXXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body is an instance of _Vector_base<T>::_M_clear (masked bytes equal to its named rows); T not determinable.
struct AutoTinyActiveFile
{
    void* resource;
    void* reader;
};
extern void __fastcall AutoTinyFinishRead_00454404(void* resource, void* reader, char* status);
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
void __fastcall DestroyElements_00471a4f(AutoTinyActiveFile* self)
{
    char status;
    AutoTinyFinishRead_00454404(self->resource, self->reader, &status);
    if (self->resource != 0)
        free(self->resource);
}