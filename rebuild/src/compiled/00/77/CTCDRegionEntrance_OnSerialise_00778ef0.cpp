// CTCDRegionEntrance::OnSerialise(CPersistContext& context, bool fullState) -- persist the "Active" flag (default true)
// Leaf: OnSerialise
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00778EF0, length 33 bytes.
// Callees: CPersistContext::Transfer<bool>(const char*, bool&, const bool&) @ 0x004045C0 (manifest label
// Transfer<signed char>, a byte-identical instance). Literal "Active" @ 0x0125A25C.
// CTCDRegionEntrance vtable 0x0123BA74 slot 1 (rtti-vtables.tsv; chunk label "CTCDRegionEntrance::vfunc_1");
// slot 1 of the CTCBase-derived vtables is OnSerialise (33 classes); `ret 8` = two arguments, the
// second unused. PDB CTCDRegionEntrance (0x10 bytes): Active +0x0c.
// Shape: the `true` default is a one-byte temporary in the high byte of the `push ecx` frame slot,
// stored after the argument pushes; `this` is advanced in place (`add ecx,0Ch`) to form &Active.
class CPersistContext { public:
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: bool 0x004045C0
};

// NF486 class port (2026-11-29, R484-5 via the direct base / R483-1): the base is the shared CTCDriverBase (its engine header under the landed
// define block below, copied from the landed includer 00/77/CTCDExperienceOrb_CTCDExperienceOrb_00779cd0.cpp). CTCDRegionEntrance stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCDriverBase.h"

class CTCDRegionEntrance : public CTCDriverBase  { public:
    bool          Active;                                   // +0x0c
    void OnSerialise(CPersistContext& context, bool fullState);
};

void CTCDRegionEntrance::OnSerialise(CPersistContext& context, bool fullState)
{
    context.Transfer("Active", Active, true);
}