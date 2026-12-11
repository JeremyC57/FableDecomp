#define FABLE_RETAIL_C3DVECTOR_CROSS_ORIGINAL_FORMAL
#define FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COPY

#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCTHINGOWNER
// CTCTavernGameCoinGolf::OnInitialActivate finds the starting marker before projecting the goal marker into board coordinates.
// Leaf: ?OnInitialActivate@CTCTavernGameCoinGolf@@UAEXXZ
// Flags: /Gr

#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE
#define FABLE_RETAIL_CTCTHINGOWNER_CONTENTS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSTYPENAME
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_LANDSCAPE_DEBUG_REPORT_PASS32
#define FABLE_RETAIL_CARRAY_DEBUG_MESSAGE_PASS29
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SHOVE_FRAME_PASS23
#define FABLE_RETAIL_CTAVERNGAMECOINGOLFDEF_SUBDEF
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_CTCTAVERNGAME_HIDEMESH
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameCoinGolfDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameCoinBase.h"
#include "engine/CTCTavernGameCoinGolf.h"
#include "fable_game.h"
#include "engine/CThingObject.h"
#include "engine/CDebugManager.h"
#include "engine/CSystemManager.h"
#include "fable_assert.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CGameDefinitionManager.h"

void CTCTavernGameCoinGolf::OnInitialActivate()
{
    CTCTavernGame::OnInitialActivate();
    CDefPointer<const CTavernGameCoinGolfDef> pdef;
    if (!GetParentThing().PeekBaseDef().GetSubDef(&pdef))
        FABLE_RETAIL_ASSERT(false);
    BoardPos = GetParentThing().GetPos();
    BoardRHSet = GetParentThing().GetPhysicsTC()->GetRHSet();
    CameraFocus = GetParentThing().GetPos();
    FindObstacles();
    const CTCThingOwner* owner = 0;
    if (GetParentThing().PeekTC(&owner)) {
        const std::list<CIntelligentPointer<CThing> >& children = owner->GetObjectList();
        std::list<CIntelligentPointer<CThing> >::const_iterator i;
        long start_def = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("COIN_GOLF_START_MARKER");
        long end_def1 = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("COIN_GOLF_GOAL_MARKER");
        long end_def2 = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("COIN_GOLF_GOAL_OBJECT");
        bool found_start = false;
        bool found_end = false;
        for (i = children.begin(); i != children.end(); ++i) {
            if (IS_THING_ALIVE(*i)) {
                CTCPhysicsBase* physics;
                if (!(*i)->GetTC(&physics))
                    FABLE_RETAIL_ASSERT(false);
                C2DVector thing_pos;
                thing_pos.X = (physics->GetPosition() - BoardPos).Dot(BoardRHSet.GetRight());
                thing_pos.Y = (physics->GetPosition() - BoardPos).Dot(BoardRHSet.GetForward());
                if ((*i)->GetDefGlobalIndex() == start_def) {
                    found_start = true;
                    CoinStartPos = thing_pos;
                    BoardPos.Z = physics->GetPosition().Z;
                    CameraFocus.Z = BoardPos.Z;
                }
            }
        }
        for (i = children.begin(); i != children.end(); ++i) {
            if (IS_THING_ALIVE(*i)) {
                CTCPhysicsBase* physics;
                if (!(*i)->GetTC(&physics))
                    FABLE_RETAIL_ASSERT(false);
                C2DVector thing_pos;
                thing_pos.X = (physics->GetPosition() - BoardPos).Dot(BoardRHSet.GetRight());
                thing_pos.Y = (physics->GetPosition() - BoardPos).Dot(BoardRHSet.GetForward());
                if ((*i)->GetDefGlobalIndex() == end_def1 && !found_end) {
                    found_end = true;
                    GoalRadius = pdef->GoalRadius;
                    GoalPos = thing_pos;
                    CThingObject* chalk_ring = CreateGamePiece(end_def2);
                    PositionMesh(chalk_ring, BoardPos, BoardRHSet, C3DVector(GoalPos.X, GoalPos.Y, 0.002f), 0.0f, 0.0f);
                }
            }
        }
        FABLE_RETAIL_ASSERT(found_start);
        FABLE_RETAIL_ASSERT(found_end);
    }
    EnableCourse(0);
}
