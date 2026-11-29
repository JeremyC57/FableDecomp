// CTCDiggingSpot::OnSerialise(CPersistContext& context, bool fullState) -- persist "Enabled" (default true, full transfers only) and "Hidden" (default false)
// Leaf: OnSerialise
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E2530, length 73 bytes.
// Callees: CPersistContext::Transfer<bool>(const char*, bool&, const bool&) @ 0x004045C0 (x2; manifest label
// Transfer<signed char>, a byte-identical instance). Literals "Enabled" @ 0x0126D58C, "Hidden" @ 0x012701EC.
// CTCDiggingSpot vtable 0x0127017C slot 1 (rtti-vtables.tsv; chunk label "CTCDiggingSpot::vfunc_1");
// slot 1 of the CTCBase-derived vtables is OnSerialise (33 classes).
// PDB CTCDiggingSpot (0x10 bytes): Enabled +0x0c, Hidden +0x0d.
// Shape: fullState is tested first and its slot is dead afterwards, so both one-byte default
// temporaries are homed in it (`lea eax,[esp+10h]` / `mov byte ptr [esp+1Ch],1|0`); `this` is
// advanced in place (`add esi,0Dh`) for the last member.
class CPersistContext { public:
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: bool 0x004045C0
};

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCDiggingSpot stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCDiggingSpot : public CTCBase  { public:
    bool          Enabled;                                  // +0x0c
    bool          Hidden;                                   // +0x0d
    void OnSerialise(CPersistContext& context, bool fullState);
};

void CTCDiggingSpot::OnSerialise(CPersistContext& context, bool fullState)
{
    if (fullState)
        context.Transfer("Enabled", Enabled, true);
    context.Transfer("Hidden", Hidden, false);
}