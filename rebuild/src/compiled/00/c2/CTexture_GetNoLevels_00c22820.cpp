// Leaf: ?ReleaseAndClearArgument_00c22820@@YIJPAVCTexture@@HPAX@Z
// Name: ReleaseAndClearArgument_00c22820 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ReleaseAndClearArgument) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?GetNoLevels@@YIJPAVCTexture@@HPAX@Z was a shared catalog label, also
//   defined at 0x00C19610, 0x00C22A20, 0x00C22B20. Callers resolve through the alias table: they keep their spelling (?remove_00c22820@TList@@QAEXABQAVCTCBase@@@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): no PDB / map name and no binder spelling in a PDB set or STLport: cheaper edit. Evidence seen: real name possible ?GetNoLevels@CVolumeTexture@@QBEJXZ on ?GetNoLevels@@YIJPAVCTexture@@HPAX@Z.
class CTexture { public:
    virtual long slot0(int v);
};

long __fastcall ReleaseAndClearArgument_00c22820(CTexture* self, int /*edx*/, void* p) {
    int* ip = (int*)p;
    long r = self->slot0(*ip);
    *ip = 0;
    return r;
}