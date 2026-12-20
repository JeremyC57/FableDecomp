// CTCSpotLight::OnSerialise(CPersistContext& context, bool loading) -- transfer the Overridden flag; when overridden, save the light info's colour, inner/outer radius, angle, width and flicker, or (loading) give the light a fresh info block and load them into it
// Leaf: ?OnSerialise@CTCSpotLight@@UAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe @ 0x007320E0, 480 bytes (`ret 8`). Label correction: the catalog says vfunc_1; vtable 0x01266FBC slot 1
//   is CTCBase::OnSerialise (33 TC classes).
// Callees: CPersistContext::Transfer<bool> 0x004045C0 / <CRGBColour> 0x006420F0 / <float> 0x00410620, operator new 0x00BFEA1A,
//   CCountedPointer<CSpotLightInfo>::Reset 0x007323D0.
// Layout: engine/CTCSpotLight.h (PLightInfo +0x10, Overridden +0x1c); CSpotLightInfo (0x18 bytes): Angle +0x00, Width +0x04,
//   InnerRadius +0x08, OuterRadius +0x0c, Flicker +0x10, Colour +0x14; CPersistContext::Mode +0x18 (1/3 = saving).
// Shape: the save test is a named bool (an inline `Mode == 1 || Mode == 3` condition puts the load arm first); the colour
//   default is a CRGBColour temporary whose ctor assigns R, G, B, A (byte stores 2, 1, 0, 3); the loaded colour goes through
//   a local and is copied into the fresh info block (the info has no ctor: `new` is not null-tested).
#include <stddef.h>
void* operator new(size_t size);                       // 0x00BFEA1A
class CRGBColour { public:
    unsigned char B, G, R, A;
    CRGBColour() {}
    CRGBColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
};
class CPersistContext { public:
    unsigned char _pad00[0x18];
    long          Mode;                                 // +0x18
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: bool 0x004045C0; CRGBColour 0x006420F0; float 0x00410620
};
// CX1: the pointer is the shared engine/CCountedPointer.h over the nested CTCSpotLight::CSpotLightInfo (`class` key, as Ego_r.pdb / FableWin.pdb mangle it), so
//   Reset binds the retail instantiation 0x007323D0.
#include "engine/CCountedPointer.h"
// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCSpotLight stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCSpotLight : public CTCBase  {
    unsigned char _pad_0xc[0x10 - 0xc];   // NF484: the derived model's bytes from the end of its bases
 public:
    class CSpotLightInfo { public:
        float      Angle;                               // +0x00
        float      Width;                               // +0x04
        float      InnerRadius;                         // +0x08
        float      OuterRadius;                         // +0x0c
        float      Flicker;                             // +0x10
        CRGBColour Colour;                              // +0x14
    };
    CCountedPointer<CSpotLightInfo> PLightInfo;         // +0x10
    void*         PLightDef_Object;                     // +0x18
    bool          Overridden;                           // +0x1c
    void OnSerialise(CPersistContext& context, bool loading);
};

// Declared only (explicit specialisation without a body): the call binds the retail copy 0x007323D0 and this object emits none, as before.
template <> void CCountedPointer<CTCSpotLight::CSpotLightInfo>::Reset(CTCSpotLight::CSpotLightInfo* data);

void CTCSpotLight::OnSerialise(CPersistContext& context, bool loading)
{
    context.Transfer("Overridden", Overridden, false);
    if (!Overridden)
        return;
    bool saving = context.Mode == 1 || context.Mode == 3;
    if (saving)
    {
        context.Transfer("Colour", PLightInfo.Data->Colour, CRGBColour(0, 0, 0, 0xff));
        context.Transfer("InnerRadius", PLightInfo.Data->InnerRadius, 0.0f);
        context.Transfer("OuterRadius", PLightInfo.Data->OuterRadius, 0.0f);
        context.Transfer("Angle", PLightInfo.Data->Angle, 0.0f);
        context.Transfer("Width", PLightInfo.Data->Width, 0.0f);
        context.Transfer("Flicker", PLightInfo.Data->Flicker, 0.0f);
    }
    else
    {
        PLightInfo.Reset(new CSpotLightInfo);
        CRGBColour colour;
        context.Transfer("Colour", colour, CRGBColour(0, 0, 0, 0xff));
        PLightInfo.Data->Colour = colour;
        context.Transfer("InnerRadius", PLightInfo.Data->InnerRadius, 0.0f);
        context.Transfer("OuterRadius", PLightInfo.Data->OuterRadius, 0.0f);
        context.Transfer("Angle", PLightInfo.Data->Angle, 0.0f);
        context.Transfer("Width", PLightInfo.Data->Width, 0.0f);
        context.Transfer("Flicker", PLightInfo.Data->Flicker, 0.0f);
    }
}