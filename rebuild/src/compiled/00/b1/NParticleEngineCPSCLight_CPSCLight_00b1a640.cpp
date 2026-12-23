// NParticleEngine::CPSCLight::CPSCLight() -- particle light component: CPSCBase base, lifetime/respawn timers and radii, the light flags (enabled + start colour), black fade colour, white start/mid/end colours, an empty primitive handle and an emptied user-point array
// Leaf: ??0CPSCLight@NParticleEngine@@QAE@XZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B1A640, length 192 bytes. Vtable 0x012A0624 (RTTI NParticleEngine::CPSCLight).
// Callees: NParticleEngine::CPSCBase::CPSCBase @ 0x00AF2620, CBaseClass::CBaseClass @ 0x0099A2D0 (the handle's base),
//          SGI __copy<12-byte> @ 0x0074CA20 (the array's clear(): erase(begin, end) = `last = copy(end, end, begin)`,
//          __fastcall with the iterator tag by reference and a null Distance*).
// Layout: Ego_r.pdb NParticleEngine::CPSCLight (0x70 bytes) -- the retail offsets equal the PDB ones; the
// handle is CEnginePrimitiveHandle (vtable 0x0122F598: CBaseClass + a counted Data pointer), the array the
// engine's 12-byte CArray<C3DVector>.
// Shape: member initialisers in declaration order. The eight one-bit flags at +0x48 are all initialised,
// so they fold into a single byte store (0x24 = LightEnabled | LightUseStartColour); the three at +0x49
// share the byte with unnamed bits, hence the `and 0F8h`. CRGBColour's (r,g,b,a) ctor stores R, G, B, A
// into a B,G,R,A byte layout. The array constructor zeroes the three pointers and then clears; its third word
// is STLport's alloc proxy (a member with its own constructor): with three plain pointers VC7.1 forwards the
// zero stores into the __copy arguments, the proxy makes it re-load [esi+64h]/[esi+60h] as retail.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

// The shared handle in place of a local model without a destructor body: that model left a copy of ~CEnginePrimitiveHandle 0x0041C4A0 here that released nothing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/CEnginePrimitiveHandle.h"

class CRGBColour { public:                               // B,G,R,A bytes over a packed 32-bit colour (4-aligned)
    union {
        struct { unsigned char B, G, R, A; };
        unsigned long Colour;
    };
    CRGBColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
};

#include "engine/C3DVector.h"

#include "engine/CArray.h"

template<class T> struct SAllocProxy { T* _M_data; SAllocProxy(T* p) : _M_data(p) { } };

namespace NParticleEngine {
class CParticleSystem;

class CPSCBase { public:                                  // vtable 0x0129F3F4
    virtual void v000();
    CParticleSystem* ParticleSystem;               // +0x04
    bool             UpdateStarted : 1;            // +0x08 bit 0
    bool             Initialised : 1;              // +0x08 bit 1
    CPSCBase();                                    // 0x00AF2620
};

class CPSCLight : public CPSCBase { public:                      // vtable 0x012A0624
    long          LightLifeTimer;                  // +0x0c
    long          LightRespawnDelayTimer;          // +0x10
    bool          LightIsAlive;                    // +0x14
    unsigned long LightPositionParam;              // +0x18
    float         LightLifeSecs;                   // +0x1c
    float         LightRespawnDelaySecs;           // +0x20
    float         LightStartTime;                  // +0x24
    float         LightTimelineSecs;               // +0x28
    float         LightStartRenderWorldRadius;     // +0x2c
    float         LightEndRenderWorldRadius;       // +0x30
    long          LightAttenuationFactor;          // +0x34
    long          LightFadeInEndInteger;           // +0x38
    long          LightFadeOutBeginInteger;        // +0x3c
    float         LightWorldRadiusFadeMinimum;     // +0x40
    CRGBColour    LightColourFadeMinimum;          // +0x44
    bool          LightWorldRadiusFadeEnable : 1;  // +0x48 bit 0
    bool          LightUseLifeSecs : 1;            // +0x48 bit 1
    bool          LightEnabled : 1;                // +0x48 bit 2
    bool          LightRespawns : 1;               // +0x48 bit 3
    bool          LightColourFadeEnable : 1;       // +0x48 bit 4
    bool          LightUseStartColour : 1;         // +0x48 bit 5
    bool          LightUseMidColour : 1;           // +0x48 bit 6
    bool          LightUseEndColour : 1;           // +0x48 bit 7
    bool          LightUseFadeColour : 1;          // +0x49 bit 0
    bool          LightUseTimelineSecs : 1;        // +0x49 bit 1
    bool          StartedTimer : 1;                // +0x49 bit 2
    CRGBColour    LightStartColour;                // +0x4c
    CRGBColour    LightMidColour;                  // +0x50
    CRGBColour    LightEndColour;                  // +0x54
    CEnginePrimitiveHandle PrimHandle;             // +0x58
    CArray<C3DVector>      LightUserPointsArray;   // +0x60
    CPSCLight();
};

CPSCLight::CPSCLight()
    : LightLifeTimer(0)
    , LightRespawnDelayTimer(0)
    , LightIsAlive(false)
    , LightLifeSecs(5.0f)
    , LightRespawnDelaySecs(0.0f)
    , LightStartTime(0.0f)
    , LightTimelineSecs(0.0f)
    , LightStartRenderWorldRadius(1.0f)
    , LightEndRenderWorldRadius(1.0f)
    , LightAttenuationFactor(0)
    , LightFadeInEndInteger(0)
    , LightFadeOutBeginInteger(1000)
    , LightWorldRadiusFadeMinimum(0.0f)
    , LightColourFadeMinimum(0, 0, 0, 0xff)
    , LightWorldRadiusFadeEnable(false)
    , LightUseLifeSecs(false)
    , LightEnabled(true)
    , LightRespawns(false)
    , LightColourFadeEnable(false)
    , LightUseStartColour(true)
    , LightUseMidColour(false)
    , LightUseEndColour(false)
    , LightUseFadeColour(false)
    , LightUseTimelineSecs(false)
    , StartedTimer(false)
    , LightStartColour(0xff, 0xff, 0xff, 0xff)
    , LightMidColour(0xff, 0xff, 0xff, 0xff)
    , LightEndColour(0xff, 0xff, 0xff, 0xff)
{
    LightUserPointsArray.clear();
}
}