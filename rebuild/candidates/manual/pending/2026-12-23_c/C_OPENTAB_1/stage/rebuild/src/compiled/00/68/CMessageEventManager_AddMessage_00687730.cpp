// CMessageEventManager::AddMessage(const CMessageEventDef&, ...) -- makes a message from its definition and puts it at the head of the list
// Leaf: ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@ABVCMessageEventDef@@ABVC3DVector@@PAVCThing@@2J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00687730, thiscall, `ret 14h`. Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb; the counter of the message ids has no name in a PDB.
// Callees: CWorld::GetFrame 0x0049D870, CBaseObject::CBaseObject 0x0099A380 and ~CBaseObject 0x0099A430, CBaseIntelligentPointer constructor 0x00A01B10,
// GetPItem 0x00A01B50, SetPItem 0x00A01B90 and destructor 0x00A01C10, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x004365B0 (the search of the
// enemy component), CMessageEvent::CMessageEvent(const CMessageEvent&) 0x00687310, malloc 0x00BFEA0E (the list node).
// Shape: the position is assigned straight after the time stamp (then the key of the component search takes the stack slot of `pos`, as in Fable.exe);
// the id of the sender is stored in each branch of an `if`; a conditional expression stores it once, behind the branches.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CTCENEMY_FACTION
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_ADDFROMDEF
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventDef.h"
#include "engine/CMessageEventManager.h"
#include "engine/CTCEnemy.h"
#include "engine/CWorld.h"

extern unsigned long g_NextMessageID;                                    // 0x0137EDB8

CMessageEvent* CMessageEventManager::AddMessage(const CMessageEventDef& def, const C3DVector& pos, CThing* originator, CThing* target,
    long extraData)
{
    CMessageEvent event;
    event.TimeStamp = CWorld::GetFrame();
    event.Pos = pos;
    event.HearingRadius = (float)def.MaxHeardRadius;
    event.SightRadius = (float)def.MaxSeenRadius;
    event.Lifespan = def.Lifespan;
    event.POriginator = originator;
    event.PTarget = target;
    event.Type = def.Type;
    event.MessageID = g_NextMessageID++;
    event.ReactionSpeechType = def.ReactionSpeechType;
    event.PTargetFaction = 0;
    if (originator)
        event.OriginatorUID = originator->GetUniqueID();
    else
        event.OriginatorUID = 0;
    if (target) {
        event.TargetUID = target->GetUniqueID();
        const CTCEnemy* enemy;
        if (target->PeekTC(TCI_ENEMY, &enemy))
            event.PTargetFaction = const_cast<CFaction*>(enemy->GetPFaction());
    } else
        event.TargetUID = 0;
    event.ExtraData = extraData;
    Messages.push_front(event);
    return &*Messages.begin();
}
