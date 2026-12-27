// CTCFishingSpot::CTCFishingSpot(CThing& thing) -- no particles, enabled
// Leaf: ??0CTCFishingSpot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B0150, 106 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, CBaseIntelligentPointer::SetPItem 0x00A01B90.
// Class tables: 0x0126D51C, 0x01238C6C.
// Unit: the file also has 0x007B0300, 0x007B06C0, as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_VT_CTCFISHINGSPOT
#include "engine/CThing.h"
#include "engine/CTCFishingSpot.h"

CTCFishingSpot::CTCFishingSpot(CThing& thing)
    : CTCBase(thing), PParticle1(0), PParticle2(0), PParticleFish(0), Enabled(true)
{
}

CTCFishingSpot::~CTCFishingSpot()
{
    RemoveParticles();
}
