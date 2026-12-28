// public: virtual bool __thiscall CThing::DrawGetEditDrawInfo(float, CEditEngineDrawInfo *) const
// Leaf: ?DrawGetEditDrawInfo@CThing@@UBE_NMPAVCEditEngineDrawInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C74B0, 53 bytes. CThing vtable 0x01239ABC slot 25.
// Callees: CCharString::operator=(const char*) @ 0x0099EFE0 with the empty literal @ 0x0122D70E.
// Shape: PlayerNumber is the signed char at retail +0x90 (PDB +0xa0), widened with `movsx`; the colour is a
// CRGBColour stored R, G, B then A (`[+16h] [+15h] [+14h]` then `[+17h]`), i.e. an inline setter taking and
// storing (r, g, b, a) over the B, G, R, A byte layout (a constructed temporary is built in a frame slot first). The first argument is unused.
// Name: ?DrawGetEditDrawInfo@CThing@@UBE_NMPAVCEditEngineDrawInfo@@@Z in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The members of CEditEngineDrawInfo are those of Ego_r.pdb; it has no shared header.
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CRGBColour.h"

class CEditEngineDrawInfo { public:
    C3DVector   Pos;                                 // +0x00
    float       Radius;                              // +0x0c
    CCharString Fullname;                            // +0x10
    CRGBColour  Colour;                              // +0x14
    long        PlayerOwner;                         // +0x18
    float       EffectRadius;                        // +0x1c
    bool        UsesEffectRadius;                    // +0x20
    float       AngleXY;                             // +0x24
};

bool CThing::DrawGetEditDrawInfo(float, CEditEngineDrawInfo* info) const
{
    info->PlayerOwner = PlayerNumber;
    info->Colour.Initialise(0x80, 0x80, 0x80, 0xff);
    info->Fullname = "";
    info->UsesEffectRadius = false;
    return true;
}
