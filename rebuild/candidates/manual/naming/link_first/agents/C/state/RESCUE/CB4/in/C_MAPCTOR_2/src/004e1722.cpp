// CRumbleDef::CRumbleDef() -- the CSubDefClassBase constructor, this class's vtable, then the two members at +0x28 and +0x34 constructed out of line
// Name fix (NF387, T3 nf381 0x0044C0C0): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI CRumbleDef : CSubDefClassBase; ??0CSubDefClassBase@@QAE@XZ in the Ego_r and FableWin definition_manager.obj; class key V in both name sets); was the made-up CShoveHaPennyRegionDef_Base.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E1722, length 34 bytes.
// Callees: the def base constructor @ 0x0044C0C0 , the map constructors @ 0x004DFAC5 (QuakeIntensities +0x28, std::map<EQuakeStrength, float>) and 0x004DFAE3 (QuakeDurations +0x34, std::map<EQuakeLength, float>). Vtable 0x0124273C = CRumbleDef (rtti-vtables.tsv; the chunk label "CFireheartMinigameDef" is propagated). Shape: the size-optimised module, the first member address formed before the vtable store; `this` is returned.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#pragma optimize("s", on)
enum EQuakeStrength;
typedef std::map<EQuakeStrength, float > CQuakeIntensityMap;
template <> std::map<EQuakeStrength, float >::map();   // 0x004DFAC5
enum EQuakeLength;
typedef std::map<EQuakeLength, float > CQuakeDurationMap;
template <> std::map<EQuakeLength, float >::map();   // 0x004DFAE3
class CSubDefClassBase { public:               // the def base whose constructor is 0x0044C0C0
    virtual void v00();
    unsigned char _pad[0x24];                      // +0x04 .. +0x28
    CSubDefClassBase();                 // 0x0044C0C0
};

class CRumbleDef : public CSubDefClassBase { public:
    CQuakeIntensityMap     QuakeIntensities;                // +0x28 (12 bytes; constructor 0x004DFAC5)
    CQuakeDurationMap      QuakeDurations;                // +0x34 (constructor 0x004DFAE3)
    virtual void v00();
    CRumbleDef();
};

CRumbleDef::CRumbleDef()
    : CSubDefClassBase()
{
}