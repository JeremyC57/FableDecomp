#pragma optimize("s",on)
// Leaf: ?AdvanceIteratorReturnOld_0057f564@@YIXPAVCRegion@@HPAHH@Z
// Name: AdvanceIteratorReturnOld_0057f564 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (AdvanceIteratorReturnOld) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
class CRegion { public: int field0; };
extern "C" int __cdecl RegionExitTextHelper(int v);
void __fastcall AdvanceIteratorReturnOld_0057f564(CRegion* self, int edx_dummy, int* out, int unused)
{
    int old = self->field0;
    self->field0 = RegionExitTextHelper(old);
    *out = old;
}