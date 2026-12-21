// Leaf: ?MatchPointType_0085a680@@YI_NPAVCTCCameraPointDefinitionBase@@PAXPAPAV1@@Z
// Name: MatchPointType_0085a680 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (MatchPointType) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
// Reconstruction of CTCCameraPointFixedPoint::GetPointType-style query
// retail 0x0072a430: virtual call to slot 0x70 returns a point-type enum;
// if it equals 7 (fixed-point), writes this into *out and returns true.

class CTCCameraPointDefinitionBase;

struct CTCCameraPointVtbl {
    // slot 0x70 / 4 = index 28
    int (__fastcall *pad[28])(CTCCameraPointDefinitionBase*);
    int (__fastcall *GetPointType)(CTCCameraPointDefinitionBase*);
};

class CTCCameraPointDefinitionBase { public:
    CTCCameraPointVtbl* vtbl;
};

bool __fastcall MatchPointType_0085a680(
    CTCCameraPointDefinitionBase* self,
    void* /*edx*/,
    CTCCameraPointDefinitionBase** out)
{
    if (self->vtbl->GetPointType(self) == 7) {
        *out = self;
        return true;
    }
    return false;
}