// CAIStateGroup_WorkBase<CAIStateGroupBase>::AcquireSeller() -- collect the creatures with a shop-keeper component (TC 0x90) within 20 units of our creature, then keep drawing a random one off the list: a candidate already in a creature interaction is skipped, otherwise our creature leaves its current interaction, starts a new type-8 interaction and the seller joins it
// Leaf: ?AcquireSeller@?$CAIStateGroup_WorkBase@VCAIStateGroupBase@@@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091A9B0, 471 bytes (+ int3 padding), plain `ret`.
// Ego_r.pdb: ?AcquireSeller@?$CAIStateGroup_WorkBase@VCAIStateGroupBase@@@@IAEXXZ.
// Callees: CThing::GetPos @ 0x004C73D0, malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (STLport list nodes), __ftol2 @ 0x00BFEA70,
//   CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000, CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase,
//   std::list<CThingCreatureBase*>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_In2DRange> > @ 0x0091A750 (Ego_r / FableWin spelling,
//   the landed row's Leaf), CAIStateGroupBase::GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890,
//   CThingCreatureBase::RemoveFromCreatureInteraction @ 0x006629B0 / NewCreatureInteraction @ 0x00662970 /
//   AddToCreatureInteraction @ 0x00662550 (Ego_r / FableWin: non-const CCountedPointer reference).
// Link-first port (B3, 2026-12): the ~200-line local model (stand-in C2DBoxI / list / filters / creature, and a same-TU non-template
//   stand-in ?FindThingsInRoughArea@CThingSearchTools@@...) is replaced by the shared headers with the define / include set of the
//   landed template row 0x0091A750 (same retail compiland). Its template body stays visible here, as in retail's TU, so this object
//   emits a pick-any copy of 0x0091A750; every pick-any COMDAT shared with that row's object is comdat_cmp IDENTICAL (39 / 0).
// Shape: the search box is the integer creature position +-20; the filters are temporaries; the size test walks the list each pass;
//   the random index is the inline GFRandom (seed step, GFROR13, unsigned `% count`), whose remainder is assigned in two arms
//   (header opt-in FABLE_RETAIL_GFRANDOM_RESULT_ARMS: retail's `mov ecx,edx ; jmp` / `xor ecx,ecx` at 0x0091AAD0..0x0091AAD8);
//   the index walk is a for loop that erases the chosen node. Interaction type 8 is a cast: no shared header names the ECreatureInteractionType enumerators.
//   Speed-optimised (default) TU.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGCREATUREBASE_INTERACTION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_GFRANDOM_RESULT_ARMS
#define FABLE_RETAIL_CTHINGCREATUREBASE_INTERACTION_JOIN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include <stddef.h>
#include "engine/CCreatureInteraction.h"
#include "engine/C2DExtentsI.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_WorkBase.h"
#include "engine/GFRandom.h"
template<class Base> void CAIStateGroup_WorkBase<Base>::AcquireSeller()
{
    C3DVector pos = this->GetCreature().GetPos();
    CThingCreatureBase* seller = 0;
    std::list<CThingCreatureBase*> sellers;
    long x = (long)pos.X;
    long y = (long)pos.Y;
    C2DBoxI area(x - 20, y - 20, x + 20, y + 20);
    this->PeekThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area,
        CFilter_Bind2<CThingFilter_HasTC, CThingFilter_In2DRange>(CThingFilter_HasTC(TCI_SHOP_KEEPER), CThingFilter_In2DRange(pos, 20.0f)), sellers);
    while (sellers.size() != 0) {
        unsigned long count = sellers.size();
        unsigned long index = GFRandom(count, this->GetPWorldSeed());
        for (std::list<CThingCreatureBase*>::iterator it = sellers.begin(); it != sellers.end(); ++it) {
            if (index == 0) {
                seller = *it;
                sellers.erase(it);
                break;
            }
            --index;
        }
        if (seller->GetPCreatureInteraction().Get() != 0)
            continue;
        if (this->GetCreature().GetPCreatureInteraction().Get() != 0)
            this->GetCreature().RemoveFromCreatureInteraction();
        this->GetCreature().NewCreatureInteraction((ECreatureInteractionType)8);
        seller->AddToCreatureInteraction(this->GetCreature().GetPCreatureInteraction());
    }
}
template class CAIStateGroup_WorkBase<CAIStateGroupBase>;
