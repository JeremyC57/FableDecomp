// public: void __thiscall std::list<struct std::pair<class CIntelligentPointer<class CThing>, long>, class std::allocator<struct std::pair<class CIntelligentPointer<class CThing>, long>>>::push_back(str
// Leaf: ?push_back@?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAEXABU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00810D40; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x008101F0 (CTCDExplosiveTrail::FrameUpdate) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?push_back@?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@std@@QAEXABU?$pair@V?$CIntelligentPointer@....
// Model: the caller 0x008101F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at c905c9bc81).
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_UPDATE_PASS28
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_C3DVECTOR_NORMALISE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_CTHING_CONSTRUCTFROMLEVELSCRIPT
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_HEIGHTZ
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCDExplosiveTrail.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CExplosiveTrailDef.h"
#include "engine/CTCTrapBase.h"
#include "engine/CThingObject.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/GFAngles.h"
#include "engine/GFTanh.h"
#include "engine/ThingAlive.h"
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/CMainGameComponent.h"
#include "engine/GFFloatRandom.h"
namespace NExplosiveTrailHelpers {
void FABLE_FASTCALL RandomiseThingOrientationAroundDirection(CThing&,const C3DVector&);
}
extern const float DELTA_NOTIONAL_ZERO;
typedef std::list<std::pair<CIntelligentPointer<CThing>,long> > TrapList;
#if defined(_MSC_VER)
#pragma inline_depth(0)
#endif
namespace std {
template<> inline pair<CIntelligentPointer<CThing>,long>::pair(const pair<CIntelligentPointer<CThing>,long>& source)
    : first(source.first), second(source.second) {}
}
#if defined(_MSC_VER)
#pragma inline_depth()
#endif
template<class T, class U>
inline void FABLE_FASTCALL GFLimitUpper(T& value, const U& limit)
{
    if (value > limit)
        value = limit;
}
namespace std {
template<> list<pair<CIntelligentPointer<CThing>,long> >::iterator
list<pair<CIntelligentPointer<CThing>,long> >::insert(iterator, const pair<CIntelligentPointer<CThing>,long>&);
}

template void std::list<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long> > >::push_back(std::pair<CIntelligentPointer<CThing>, long> const &);
