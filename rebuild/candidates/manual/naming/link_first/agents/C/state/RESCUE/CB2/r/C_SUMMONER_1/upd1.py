K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SUMMONER_1/'
D='''CTHINGCREATUREBASE_ACTIONQUERY IS_THING_ALIVE IS_THING_ALIVE_NOINLINE CINTELLIGENTPOINTER_COMPARE_ITEM_NE CINTELLIGENTPOINTER_CONVERT_MUTABLE_OUTOFLINE CWORLD CMAINGAMECOMPONENT CTCSTEALTH CTCSTEALTH_STATTYPE CTHING_GETTC_EXPANDED NSTEALTH_EDANGERSTATUS CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_CLASS CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_DTOR_CALLED CTCCARRYING CTHINGAICREATURE_ISAISUSPENDED'''.split()
head=''.join('#define FABLE_RETAIL_%s\n'%d for d in D)+'#include "engine/fable_ai_action_enums.h"\n#include "unit.cpp"\n'+''.join('#include "engine/%s.h"\n'%x for x in 'CTCStealth CTCCarrying CWorld CMainGameComponent ThingAlive CCreatureAction_SummonerSheatheWeapon CCreatureAction_SummonerLightningOrbInto'.split())
b=r'''
static inline bool IsTargetAlive(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

void CAIStateGroup_SummonerLightningAttack::Update()
{
    if (IsTargetAlive(PTarget) && !GetCreature().IsAISuspended()) {
        CTCStealth* stealth;
        if (PTarget->GetTC(&stealth))
            stealth->SetAsInDanger(GetCreature(), NStealth::DANGER_STATUS_RANGED_COMBAT);
        const CTCCarrying* carrying;
        if (GetCreature().PeekTC(&carrying)) {
            for (;;) {
                CThing* weapon = carrying->GetThingInPrimarySlot();
                if (!weapon)
                    break;
                if (weapon->IsDead())
                    continue;
                EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerSheatheWeapon(GetCreature()), false);
                if (result != AI_ACTION_TERMINATE_PROCESS)
                    continue;
                Terminate();
                return;
            }
        }
        if (IsTargetAlive(PTarget)) {
            if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PTarget, 1, 0.013888889f) != AI_ACTION_TERMINATE_PROCESS) {
                if (IS_THING_ALIVE(PTarget)) {
                    CThingAICreature& creature = GetCreature();
                    EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerLightningOrbInto(creature, *PTarget), false);
                    if (result == AI_ACTION_TERMINATE_PROCESS) {
                        Terminate();
                        return;
                    }
                }
                while (GetCreature().IsPerformingAnyAction()) {
                    if (AIAction_DoNothing() == AI_ACTION_TERMINATE_PROCESS) {
                        Terminate();
                        return;
                    }
                }
                EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerLightningIdle(GetCreature()), false);
                if (result != AI_ACTION_TERMINATE_PROCESS) {
                    float delay = PDef->LightningSecondsToWaitBeforeReuse;
                    CWorld* world = &GetWorld();
                    long fps = CMainGameComponent::GetConstantFPS();
                    NextFrameForPreemptiveUse = (long)((float)world->GetFrame() + (float)fps * delay);
                }
            }
        }
    }
    Terminate();
}
'''
open(K+'u/upd1.cpp','w').write(head+b)
