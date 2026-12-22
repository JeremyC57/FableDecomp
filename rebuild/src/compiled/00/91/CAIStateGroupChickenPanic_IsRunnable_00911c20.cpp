// CAIStateGroup_ChickenPanic::IsRunnable() -- panic when an attacker is within 8 units and attacked recently, or when hit by an air-guitar expression
// Leaf: ?IsRunnable@CAIStateGroup_ChickenPanic@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00911C20, length 361 bytes (same TU as Update 0x00911D90).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::PeekPos @ 0x004C73D0, CAIStateGroupBase::GetPFrameWorld
//          @ 0x008FCFC0 (only evaluated for the static frame call), GFGetCurrentFrame @ 0x0049D870, CVectorMap::LowerBound const
//          @ 0x004365B0, CTCEntityEvents::GetEvent<const CEventHitBy, CEventFilter_None> @ 0x008AF0A0, the hit def's virtual slot
//          10 (+0x28, CDefString by value), CDefString::operator==(const char*) const @ 0x005B3440 ("EXPRESSION_AIR_GUITAR"
//          @ 0x0124F5A4), the def's slot 1 release, CThingCreatureBase::SetAttackedByCreature @ 0x006624F0.
// Globals: panic memory (frames / 10) @ 0x01375550 (int), 64.0f @ 0x0126973C, 10.0f @ 0x01237F0C, the unsigned-conversion
//          bias 4294967296.0f @ 0x0122DCB4.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_CTHINGCREATUREBASE_PEEKWFLASTATTACKEDBY
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETATTACKEDBYCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_COMBAT_DIALOGUE_EVENTS_PASS32
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY
#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETTERS
#include <string.h>
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CDefString.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/NEntityEvents_CEventFilter_None.h"
#include "engine/CExpressionDef.h"
#include "engine/CAIStateGroup_ChickenPanic.h"

bool CAIStateGroup_ChickenPanic::IsRunnable()
{
    if (GetCreature().GetPLastAttackedByCreature()) {
        CThingAICreature& creature = GetCreature();
        const C3DVector& attacker_pos = creature.GetPLastAttackedByCreature()->GetPos();
        const C3DVector& pos = creature.GetPos();
        C2DVector delta;
        delta.X = pos.X - attacker_pos.X;
        delta.Y = pos.Y - attacker_pos.Y;
        if (delta.X * delta.X + delta.Y * delta.Y < 64.0f) {
            CWorld& world = GetWorld();
            unsigned long attacked_frame = GetCreature().PeekWFLastAttackedByCreature();
            long frames_per_second = CMainGameComponent::GetConstantFPS();
            if ((float)(world.GetFrame() - attacked_frame) < (float)frames_per_second * 10.0f)
                return true;
        }
    }
    {
        const CTCEntityEvents* ptc_events = 0;
        GetCreature().PeekTC(TCI_ENTITY_EVENTS, &ptc_events);
        NEntityEvents::CEventExpressionPerformedTo* pevent = 0;
        if (ptc_events->GetEvent(&pevent, NEntityEvents::CEventFilter_None())) {
            bool air_guitar = pevent->GetPExpressionDef()->GetInstantiationName() == "EXPRESSION_AIR_GUITAR";
            if (air_guitar) {
                GetCreature().SetAttackedByCreature(pevent->GetPPerformedBy());
                return true;
            }
        }
    }
    return false;
}
