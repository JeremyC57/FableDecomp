// CCpuInfo::GetCyrixModelName() -- names a Cyrix processor from its CPUID family / model: family 4 "MediaGX"; family 5 model 2 "6x86", model 4 "GXm"; family 6 model 0 "6x86MX", model 5 "Cyrix III"; everything else "<unknown>"
// Leaf: ?GetCyrixModelName@CCpuInfo@@QBEPBDXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C52C40, 75 bytes, thiscall, `ret`. No callees; string literals "MediaGX" 0x012B8900,
//   "6x86" 0x012B890C, "GXm" 0x012B8908, "6x86MX" 0x012B8920, "Cyrix III" 0x012B8914, "<unknown>" 0x012B8830.
// Identity: the CPU-identification helper set of the landed CCpuInfo::GetIntelModelName 0x00C52AD0 and
//   GetCentaurModelName 0x00C52C90 (this row sits between the AMD 0x00C52BB0 and Centaur namers; only caller 0x00C53164
//   in the CPU identification). Descriptive (no PDB covers this helper). Label correction: the manifest row
//   "CEngineInternalPrimitiveParticleGroup::GetRenderLayerMask" is propagated.
// Layout: the landed CCpuInfo model (Family +4, Stepping +8, Model +0xc).
// Shape: the three-case switch lowers to `sub eax,4 ; je ; dec eax ; je ; dec eax ; jne`; the model tests are if-chains.
// Name: descriptive, as the landed siblings GetIntelModelName 0x00C52AD0 / GetAMDModelName 0x00C52BB0 / GetCentaurModelName 0x00C52C90
//   (no PDB, FSE, EgoCore or sibling-repo source names it); the landed caller DetectCpu 0x00C52E40 binds ?GetCyrixModelName@CCpuInfo@@QBEPBDXZ.
// Inferred: the family-5 arm's closing `if (Model < 2 || Model > 4) return "<unknown>";` is fitted (the landed AMD namer 0x00C52BB0's
//   device). It is behaviour-neutral (every path of the arm returns "<unknown>" there) and VC7.1 removes both compares, so it emits no
//   bytes. Its two extra Model references raise the family-5 Model temporary over `this` in c2's colouring (c2prio.py: priority 12 -> 24
//   against this 20), so the load takes eax as retail does (0x00C52C66 `mov eax,[ecx+0Ch]`); without it ours is `mov ecx,[ecx+0Ch]`.
//   Measured: no closing test, one dead test (`Model > 4`, `Model >= 5`, also with unsigned Model) and `Model != 2 && Model != 4`
//   (folded early) keep ecx (2 hunks); case order, block-local model, else-chains, a C function: inert (run 15).
struct CCpuInfo {
    unsigned char _pad[4];
    long Family;                                         // +4
    unsigned long Stepping;                              // +8
    long Model;                                          // +0xc
    const char* GetCyrixModelName() const;
};

const char* CCpuInfo::GetCyrixModelName() const
{
    switch (Family) {
    case 4:
        return "MediaGX";
    case 5:
        if (Model == 2)
            return "6x86";
        if (Model == 4)
            return "GXm";
        if (Model < 2 || Model > 4)
            return "<unknown>";
        break;
    case 6:
        if (Model == 0)
            return "6x86MX";
        if (Model == 5)
            return "Cyrix III";
        break;
    }
    return "<unknown>";
}