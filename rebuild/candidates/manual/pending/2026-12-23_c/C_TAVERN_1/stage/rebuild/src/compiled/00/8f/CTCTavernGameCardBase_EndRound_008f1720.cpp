// CTCTavernGameCardBase::EndRound() -- base EndRound, clears the highlight off the highlighted card's graphic appearance, empties the card list and forgets the selected and highlighted cards
// Leaf: ?EndRound@CTCTavernGameCardBase@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F1720, 171 bytes (plain `ret`); CTCTavernGameCardBase vtable 0x01288294
// slot 33. Ego_r.pdb `?EndRound@CTCTavernGameCardBase@@UAEXXZ`.
// Callees: CTCTavernGame::EndRound() 0x005E9AA0 (non-virtual base call; the landed SpotTheAddition override 0x007D7BA0
//          spells it `vfunc_33`, Ego_r.pdb's source order NewGame, NewRound, EndRound names it); CVectorMap<
//          ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (the inline GetTC, interface 0x5B = word 2 bit 27);
//          NGraphicAppearance::CTCGraphicAppearance::SetAsHighlighted(float, float, const CRGBColour&, bool, bool,
//          EAppearanceMeshEffectPriority, void*) 0x004C04C0; memmove 0x00BFEAE6 (the STLport __copy_trivial of the
//          inline clear()).
// Layout (retail, as the landed constructor 0x008F1CD0: CTCTavernGame is 0xf0 bytes and every vector 12): Cards +0x128,
//         SelectedCard +0x308, HighlightedCard +0x30c; CCard::Thing +0x00; the thing's interface bitset +0x20, map +0x44.
// Shape: `T* p = 0; if (HasTC(k)) p = GetTC(k);` preloads the `xor ecx,ecx`, and GetTC's end/hit choice written as ONE
//        ternary on the entry lands the component straight in ecx for the call (an if-reassign form routes it via eax); the CRGBColour(0, 0, 0, 0) temporary assigns
//        R, G, B, A in its body (stores +2, +1, +0, +3) and shares the lookup key's `push ecx` frame word; the two 0.0f
//        arguments ride in the shared zero register; Cards.clear() is the STLport erase(begin(), end()) through
//        __copy_trivial (`cmp eax,eax` on the twice-loaded finish pointer).
// Account C (2026-12-27): the local STLport, CThing, CCard, CTCTavernGame and CTCTavernGameCardBase models are gone; the classes come from the shared headers. Name: ?EndRound@CTCTavernGame@@UAEXXZ (Ego_r.pdb, Ego_d.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HIGHLIGHT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENDROUND
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "fable_game.h"
#include "engine/CThingObject.h"
#include "engine/CRightHandedSet.h"
#include "engine/CRGBColour.h"
#include "engine/CTCTavernGameCardBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

void CTCTavernGameCardBase::EndRound()
{
    CTCTavernGame::EndRound();
    if (HighlightedCard) {
        CThing* thing = HighlightedCard->Thing;
        NGraphicAppearance::CTCGraphicAppearance* appearance = 0;
        if (thing->HasTC(TCI_GRAPHIC_APPEARANCE_NEW))
            appearance = (NGraphicAppearance::CTCGraphicAppearance*)&thing->GetTC(TCI_GRAPHIC_APPEARANCE_NEW);
        appearance->SetAsHighlighted(0.0f, 0.0f, CRGBColour(0, 0, 0, 0), false, false,
                                     NGraphicAppearance::MESH_EFFECT_PRIORITY_TARGETING, this);
    }
    Cards.clear();
    SelectedCard = 0;
    HighlightedCard = 0;
}