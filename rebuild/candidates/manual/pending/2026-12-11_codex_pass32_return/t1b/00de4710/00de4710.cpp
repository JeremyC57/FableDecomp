// Leaf: ?DisappearFollowers@CQ_RansomVictimScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
// Inline-budget: retain the shared pair of out-of-line vector destructors at
// the six cold cancellation sites. Their size-optimized helpers and the two
// fastcall dispatch wrappers also reproduce the linked pick-any bodies.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_RANSOMVICTIMSCRIPT_METHODS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_RansomVictimScript.h"

#ifdef _MSC_VER
#pragma optimize("s", on)
__declspec(noinline)
#endif
inline bool CScriptGameResourceObjectScriptedThingBase::IsValid() const
{
    return !PImp.IsNull();
}

namespace std {
template<> inline void FABLE_FASTCALL __destroy_aux(
    CScriptGameResourceObjectScriptedThingBase* first,
    CScriptGameResourceObjectScriptedThingBase* last,
    const __false_type&)
{
    for (; first != last; ++first)
        _Destroy(&*first);
}

template<> inline void vector<CScriptGameResourceObjectScriptedThingBase>::resize(size_type n)
{
    resize(n, CScriptGameResourceObjectScriptedThingBase());
}

template<> inline vector<CScriptGameResourceObjectScriptedThingBase>::~vector()
{
    _Destroy(this->_M_start, this->_M_finish);
}
}

#ifdef _MSC_VER
#pragma optimize("", on)
#endif

void NScript::CQ_RansomVictimScript::DisappearFollowers()
{
    TRetVoid _Fail_Val;
    std::vector<CScriptThing> Followers;
    std::vector<CScriptGameResourceObjectScriptedThingBase> FollowerHandles;
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Game.IsRegionLoaded("WitchwoodCavern") && !RescuedVictim) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.GetFollowingEntityList(Game.GetHero(), Followers);
            long num_followers = Followers.size();
            FollowerHandles.resize(num_followers);
            if (false) {} else for (long i = 0; i < num_followers; i++) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (FollowerHandles[i].IsValid()) FollowerHandles[i].Release();
                while (!Game.StartScriptingEntity(Followers[i], FollowerHandles[i], SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game.NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.EntitySetAlpha(Followers[i], 0.0f, true);
                Game.SetIsThingForcePushable(Followers[i], false);
                Game.EntitySetAsRespondToHit(Followers[i], false);
                Game.EntitySetAsDamageable(Followers[i], false);
                Game.EntitySetTargetable(Followers[i], false);
                Game.EntitySetAsDisplayingEmoteIcon(Followers[i], false);
                Game.EntitySetAsHiddenOnMiniMap(Followers[i], true);
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (!(!Game.IsRegionLoaded("WitchwoodCavern"))) {
                Game.NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            if (false) {} else for (long i = 0; i < num_followers; i++) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                if (FollowerHandles[i].IsValid()) FollowerHandles[i].Release();
                Game.EntitySetAlpha(Followers[i], 1.0f, true);
                Game.SetIsThingForcePushable(Followers[i], true);
                Game.EntitySetAsRespondToHit(Followers[i], true);
                Game.EntitySetAsDamageable(Followers[i], true);
                Game.EntitySetTargetable(Followers[i], true);
                Game.EntitySetAsDisplayingEmoteIcon(Followers[i], true);
                Game.EntitySetAsHiddenOnMiniMap(Followers[i], false);
            }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
