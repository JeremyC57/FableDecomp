// CTCFollowed::CullNullFollowers() -- drop every follower and AI follower that is gone or dead from the two follower lists (refreshing the player GUI after each dropped follower) and re-show the emote icon of every remaining one
// Leaf: ?CullNullFollowers@CTCFollowed@@IAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
//
// Retail 0x006D5260, 340 bytes (8-aligned ebp frame, plain `ret`).
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10
// (CIntelligentPointer<CThing> vtable 0x01238C6C, CIntelligentPointer<CThingAICreature> vtable 0x0123E7E0), the element's virtual
// destructor (slot 0, flag 0) and CRT `free` @ 0x00BFEA14 in the inlined list erase, CPlayerGui::UpdateMiniMapMarkers(bool) @ 0x004378C0 on
// (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790, CTCFollowed::AddEmoteIcon(CThing&) @ 0x006D4FD0.
// Layout = Ego_r.pdb CTCFollowed: Followers +0x0c, AIFollowers +0x10 (retail STLport lists are one node pointer each; the PDB's
// are 12 bytes); list node {next, prev, CIntelligentPointer data (+8)}; CThing Dead bit 0 of +0x91.
// Shape: each loop copies the element into a local intelligent pointer (default base ctor + SetPItem(GetPItem())), tests it with
// the IS_THING_ALIVE double GetPItem, erases with the inline STLport list erase (destroy through the element pointer = virtual
// destructor call, then free the node).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CPlayerGui.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CTCFollowed.h"

// The unused pick-any copy list<CIntelligentPointer<CThingAICreature> >::erase is the size-mode home 0x0065DE1D; the text is the shared header's.
namespace std {
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline list<CIntelligentPointer<CThingAICreature> >::iterator list<CIntelligentPointer<CThingAICreature> >::erase(iterator position) {
    _List_node_base* next_node=position._M_node->_M_next;
    _List_node_base* prev_node=position._M_node->_M_prev;
    _List_node<CIntelligentPointer<CThingAICreature> >* n=(_List_node<CIntelligentPointer<CThingAICreature> >*)position._M_node;
    prev_node->_M_next=next_node;
    next_node->_M_prev=prev_node;
    _Destroy(&n->_M_data);
    this->_M_node.deallocate(n,1);
    return iterator(next_node);
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}

void CTCFollowed::CullNullFollowers()
{
    {
        std::list<CIntelligentPointer<CThing> >::iterator it = Followers.begin();
        while (it != Followers.end()) {
            CIntelligentPointer<CThing> follower(*it);
            if (!IS_THING_ALIVE(follower)) {
                it = Followers.erase(it);
                CPlayerGui::Get().UpdateMiniMapMarkers(false);
            } else {
                AddEmoteIcon(*follower.Get());
                ++it;
            }
        }
    }
    std::list<CIntelligentPointer<CThingAICreature> >::iterator it = AIFollowers.begin();
    while (it != AIFollowers.end()) {
        CIntelligentPointer<CThingAICreature> follower(*it);
        if (!IS_THING_ALIVE(follower)) {
            it = AIFollowers.erase(it);
        } else {
            AddEmoteIcon(*follower.Get());
            ++it;
        }
    }
}
