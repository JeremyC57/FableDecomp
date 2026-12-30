// CTCKraken::UpdateTentaclesOnly() -- pick the tentacle closest to the target into AttackingTentacleIterator and, when one was found, set that tentacle component's Tracking flag
// Leaf: ?UpdateTentaclesOnly@CTCKraken@@AAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FB4A0, length 92 bytes.
// Callees: CTCKraken::GetClosestTentacleToTarget(list iterator*) @ 0x007FB270, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (the interface-map search).
// Layout (local model, no engine header): AttackingTentacleIterator at +0x48 (PDB +0x58: the two retail STLport lists before it
// are 4 bytes each); the list node holds CIntelligentPointer<CThing> at +8; CTCKrakenTentacle::Tracking at +0x29 (PDB).
// Shape: the thing's inline GetInterface(type, &out) of the landed 0x007504E0 family with type 227 (CTCKrakenTentacle: word 7,
// bit 3 -> `test byte ptr [eax+3Ch],8`; key 0E3h in the `push ecx` frame slot); its bool is ignored, so the absent path
// stores through the uninitialised out word (`mov eax,[esp+4]`) and the Tracking store is duplicated into both paths.
// The template is `__forceinline` here: behind the GetPItem call VC7.1 otherwise emits it out of line.
class CBaseObject;
class CTCBase;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CIntelligentPointer.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCKrakenTentacle { public:                          // interface 227
    unsigned char _pad_0x00[0x29];
    bool          Tracking;                         // +0x29
};

typedef std::list<CIntelligentPointer<CThing>, std::allocator<CIntelligentPointer<CThing> > >::iterator STentacleIterator;

class CTCKraken { public:
    unsigned char     _pad_0x00[0x48];
    STentacleIterator AttackingTentacleIterator;    // +0x48
private:
    bool GetClosestTentacleToTarget(STentacleIterator& closest);   // 0x007FB270
    void UpdateTentaclesOnly(); public:
};

void CTCKraken::UpdateTentaclesOnly()
{
    if (GetClosestTentacleToTarget(AttackingTentacleIterator)) {
        CTCKrakenTentacle* tentacle;
        ((CThing*)(*AttackingTentacleIterator).GetPItem())->GetTC(TCI_KRAKEN_TENTACLE, &tentacle);
        tentacle->Tracking = true;
    }
}
