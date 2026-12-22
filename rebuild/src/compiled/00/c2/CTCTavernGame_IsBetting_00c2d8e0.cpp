// Leaf: ?IsAnyMemberNonZero_00c2d8e0@@YI_NPAVCTCTavernGame@@@Z
// Name: IsAnyMemberNonZero_00c2d8e0 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (IsAnyMemberNonZero) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?IsBetting@@YI_NPAVCTCTavernGame@@@Z was a shared catalog label, also
//   defined at 0x00C3C980. Callers resolve through the alias table: they keep their spelling (?HasLoop@CAudioFormat@@QAEJXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): no PDB / map name and no binder spelling in a PDB set or STLport: cheaper edit. Evidence seen: real name possible ?IsBetting@CTCTavernGame@@QAE_NXZ on ?IsBetting@@YI_NPAVCTCTavernGame@@@Z.
class CTCTavernGame { public:
    unsigned int pad0;   // +0
    unsigned int a;      // +4
    unsigned int b;      // +8
};

bool __fastcall IsAnyMemberNonZero_00c2d8e0(CTCTavernGame *self)
{
    return self->a > 0 || self->b > 0;
}