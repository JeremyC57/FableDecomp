#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#ifndef FABLE_MODEL_007D3F80
#define FABLE_RETAIL_DEFINITION_INDEX_OWNER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_COIN_GOLF_BOOL_RESULT_PASS33
#define FABLE_RETAIL_COIN_GOLF_ALIVE_RETURN_PASS32
#define FABLE_RETAIL_COIN_GOLF_CAST_RESULT_PASS32
#define FABLE_RETAIL_UPDATEAI_VECTOR_SUB_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22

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
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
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
#include "engine/GFDebugPDynamicCast.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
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

#ifdef GAME_COMP_DEBUG
#if defined(_MSC_VER)
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent(void);
#define COIN_BREAK() do { if (IsDebuggerPresent()) __debugbreak(); } while (false)
#else
#include <cassert>
#define COIN_BREAK() assert(false)
#endif
extern CDebugManager* GPLibDebugManager;
CCharString FABLE_FASTCALL operator+(const CCharString&, const char*);
#define COIN_SUCCESS(condition, line) do { \
    if (!(condition) && (!GPLibDebugManager || GPLibDebugManager->DoErrorMessage( \
            CCharString(""), CCharString("Failed success assert on ") + #condition, CWideString(L"tc_tavern_game_coin_golf.cpp"), (line), NDebugManager::ERROR_TYPE_CRITICAL))) \
        COIN_BREAK(); \
} while (false)
#define COIN_WARNING(text, line) do { \
    if (GFGetSystemManager()->GetDebugManager()->DoErrorMessage(CCharString(""), CCharString(text), \
            CWideString(L"tc_tavern_game_coin_golf.cpp"), (line), NDebugManager::ERROR_TYPE_WARNING)) \
        COIN_BREAK(); \
} while (false)
#else
#define COIN_WARNING(text, line) ((void)0)
#define COIN_SUCCESS(condition, line) do { if (!(condition)) { FABLE_RETAIL_ASSERT(false); } } while (false)
#endif

// Ego_d lines 109 and 130 branch around each iterator loop on a constant false.
#define COIN_FOR_EACH(it, list) if (false) {} else for ((it) = (list).begin(); (it) != (list).end(); ++(it))

#ifndef FABLE_TEST_GOLF_DECLARATIONS
inline __declspec(noinline) CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get() { return *PClass; }
#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
inline __declspec(noinline) CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)
{
    LoadDef(index);
    return InstantiatedDefs[index]->PDef;
}

#endif
#endif
#ifndef FABLE_TEST_GOLF_DECLARATIONS
void CTCTavernGameCoinGolf::OnInitialActivate()
{
    CTCTavernGame::OnInitialActivate();
    CDefPointer<const CTavernGameCoinGolfDef> pdef;
    COIN_SUCCESS(GetParentThing().PeekBaseDef().GetSubDef(&pdef), 92);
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
        COIN_FOR_EACH(i, children) {
            if (IS_THING_ALIVE(*i)) {
                CTCPhysicsBase* physics;
                COIN_SUCCESS((*i)->GetTC(&physics), 115);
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
        COIN_FOR_EACH(i, children) {
            if (IS_THING_ALIVE(*i)) {
                CTCPhysicsBase* physics;
                COIN_SUCCESS((*i)->GetTC(&physics), 136);
                C2DVector thing_pos;
                thing_pos.X = (physics->GetPosition() - BoardPos).Dot(BoardRHSet.GetRight());
                thing_pos.Y = (physics->GetPosition() - BoardPos).Dot(BoardRHSet.GetForward());
                if ((*i)->GetDefGlobalIndex() == end_def1) {
                    if (!found_end) {
                        found_end = true;
                        GoalRadius = pdef->GoalRadius;
                        GoalPos = thing_pos;
                        CThingObject* chalk_ring = CreateGamePiece(end_def2);
                        PositionMesh(chalk_ring, BoardPos, BoardRHSet, C3DVector(GoalPos.X, GoalPos.Y, 0.002f), 0.0f, 0.0f);
                    }
                }
            }
        }
        if (!found_start) COIN_WARNING("Couldn't find start of coin golf", 157);
        if (!found_end) COIN_WARNING("Couldn't find goal of coin golf", 161);
    }
    EnableCourse(0);
}

#endif
