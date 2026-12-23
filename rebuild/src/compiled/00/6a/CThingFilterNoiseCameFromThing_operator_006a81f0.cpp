// CThingFilter_NoiseCameFromThing::operator()(const CThing& thing) const -- true when the thing's interface-0x37 component names the filter's source thing (component accessor == Thing)
// Leaf: ??RCThingFilter_NoiseCameFromThing@@QBE_NABVCThing@@@Z
// Name: Ego_r.pdb (0x005A3FD0) and FableWin.pdb (0x01F92FE0); caller 0x007461C0 binds it. The class is
//   engine/CThingNoiseFilters.h's; 0x00744FB0 calls this function.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A81F0, length 79 bytes (+ int3 padding).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0, CTCNoise::GetCreator() const @ 0x007498D0
// (manifest "_Cons_val<...>" is a propagated label; it returns the noise's creator).
// Layout: PDB CThingFilter_NoiseCameFromThing { CThing* Thing; } (+0); interface 0x37 -> bitset word 1 bit 23.
// Shape: `cmp eax,[edi]` -- the call result is the left operand; byte-constant exits.
class CTCBase;

#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

// NF168: interface 0x37 (TCI_NOISE) is CTCNoise (engine/CTCNoise.h); the accessor 0x007498D0 is Ego_r.pdb / FableWin.pdb
//   ?GetCreator@CTCNoise@@QBEPBVCThing@@XZ (reads Creator +0x48), replacing the CTCInterface37::GetSourceThing stand-in.
#define FABLE_RETAIL_CTHINGFILTER_NOISECAMEFROMTHING_DECL
#include "engine/CThingNoiseFilters.h"

bool CThingFilter_NoiseCameFromThing::operator()(const CThing& thing) const
{
    const CTCNoise* component;
    if (thing.PeekTC(TCI_NOISE, &component) && component->GetCreator() == &Thing)
        return true;
    return false;
}