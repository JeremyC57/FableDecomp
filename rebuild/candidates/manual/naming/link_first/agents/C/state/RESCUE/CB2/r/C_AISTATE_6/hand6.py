# hand6.py [ROW..] : the behaviour rows of the 17 classes on the shared headers (run in a tree at HEAD)
import re,glob,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_AISTATE_6/'
sys.path.insert(0,R); from gen6b import B
CL=dict(reversed(l.split()) for l in open(R+'beh.tsv'))
D0='CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING CTHING_GETTC_EXPANDED CINTELLIGENTPOINTER CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE C3DVECTOR CAISTATEGROUPBASE CAISTATEGROUPBASE_MEMBERS CAISTATEGROUPBASE_GETCREATURE CAIBRAIN_GETCREATURE'.split()
I0='fable_compiler.h fable_string.h stlport/fable_containers.h engine/fable_ai_action_enums.h engine/C3DVector.h engine/ETCInterfaceType.h engine/CThing.h engine/CTCBase.h engine/CIntelligentPointer.h engine/CThingCreatureBase.h engine/CThingAICreature.h engine/CAIStateGroupBase.h engine/CAIBrain.h'.split()
ACT=['CCREATUREACTIONBASE','CCREATUREACTION_PLAYANIMATION','CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR']; ACI=['engine/CSoundPair.h','engine/CCreatureAction_PlayAnimation.h']
LEAF={'00902849':'?GetLeafConfrontationSpeech@CAIStateGroup_MinionBehaviourSad@@UBE?AW4EReactionSpeechType@@XZ','009167f0':'?IsRunnable@CAIStateGroup_StayNearSchool@@UAE_NXZ','00916910':'?Update@CAIStateGroup_StayNearSchool@@UAEXXZ','0096f240':'?IsRunnableLeaf@CAIStateGroup_MinionBehaviourSad@@UAE_NXZ'}
want=set(sys.argv[1:]); done=[]
def lead(t):
    o=[]; prag=False
    for l in t.split('\n'):
        if l.startswith('//') or l=='': o.append(l)
        elif re.match(r'#pragma optimize\("s", ?on\)',l): o.append(l); prag=True
        else: break
    while o and o[-1]=='': o.pop()
    return o
def row(a,body,d='',i='',pre='',drop='',base=True,note=''):
    c=CL[a]; n='CAIStateGroup_'+c
    if want and a not in want: return
    t=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read()
    defs=[x for x in D0 if x not in drop.split()]+['CAISTATEGROUP_'+x for x in B.get(c,[])]+(['CAISTATEGROUPBEHAVIOURBASE','CTCPERCEIVETHING','CTCPERCEIVETHING_AWARENESS','CAISTATEGROUPBEHAVIOURBASE_GETCREATUREMODEMANAGER'] if c=='MinionBehaviourSad' else [])+d.split(); incs=[x for x in I0 if x not in drop.split()]+['engine/%s.h'%x if '/' not in x and not x.endswith('.h') else x for x in i.split()]+['engine/%s.h'%n]
    ld=lead(t)
    if not any(x.startswith('// Leaf:') for x in ld): ld.insert(1,'// Leaf: '+LEAF[a])
    o=ld+(['// '+note] if note else [])+['#define FABLE_RETAIL_'+x for x in dict.fromkeys(defs)]+['#include "%s"'%x for x in dict.fromkeys(incs)]
    if pre: o+=['']+pre.strip('\n').split('\n')
    open(R+'e/%s.cpp'%a,'w').write('\n'.join(o)+'\n\n'+body.strip('\n')+'\n'); done.append(a)
ALIVE='IS_THING_ALIVE'
CROWD='''// ?IsActive@CTCCreatureGroupBoastingCrowd@@QBE_NXZ (both PDBs, public), expanded here.
inline bool CTCCreatureGroupBoastingCrowd::IsActive() const { return CrowdState != EBCS_OFFLINE && CrowdState != EBCS_HERO_ATTACKED_CROWD; }'''
HERO='''
// ?PeekPHero@CTCCreatureGroupBoastingCrowd@@QBEPAVCThing@@XZ (both PDBs, public), expanded here.
inline CThing* CTCCreatureGroupBoastingCrowd::PeekPHero() const { return PHero.Get(); }'''
ACN='CCOUNTEDPOINTER CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR VT_CCOMBATACTIONBASE'
ROR='long __fastcall GFROR13(unsigned long value);   // 0x00497890'
row('00913f00','''void CAIStateGroup_BirdFlyToFood::Update()
{
    FrameLastFoundFood = PeekWorld().GetFrame();
    AIAction_RandomFlyToPos(FoodPos);
    Terminate();
}''','CAISTATEGROUPBASE_PEEK CWORLD','CWorld')
row('00913eb0','''void CAIStateGroup_SmallBirdWander::Update()
{
    C3DVector target;
    if (!GetRandomFlightPos(GetCreature().GetPos(), 15.0f, target, true)) {
        Terminate();
        return;
    }
    AIAction_RandomFlyToPos(target);
    Terminate();
}''')
row('0093cfe0','''void CAIStateGroup_ButterflyWander::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority script_priority, const CCharString& name)
{
    StartPos = creature.PeekPos();
    CAIStateGroupBase::Initialise(brain, creature, priority, script_priority, name);
}''')
row('0093d030','''void CAIStateGroup_ButterflyWander::Update()
{
    C3DVector target;
    if (!GetRandomFlightPos(StartPos, 15.0f, target, true)) {
        Terminate();
        return;
    }
    if (AIAction_RandomFlyToPos(target) == AI_ACTION_FINISHED) {
        unsigned long* seed = GetPWorldSeed();
        *seed = *seed * 0x24a1 + 0x24df;
        *seed = GFROR13(*seed);
        long count = *seed % 6;
        for (long i = 0; i <= count; ++i) {
            bool failed;
            {
                CCharString animation("ST_IDLE");
                failed = AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), animation, CSoundPair(),
                    false, true, false, 0, 0), false) != AI_ACTION_FINISHED;
            }
            if (failed)
                break;
        }
    }
    Terminate();
}''',' '.join(ACT)+' CAISTATEGROUPBASE_PERFORMACTION',' '.join(ACI),ROR)
row('00911f20','''void CAIStateGroup_FireflyWander::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority script_priority, const CCharString& name)
{
    StartPos = creature.PeekPos();
    FrameLastChanged = 0;
    MinHeightToKeepAboveGround = 0.7f;
    MaxHeightAboveGround = 2.5f;
    FlightRange = 6.0f;
    CAIStateGroupBase::Initialise(brain, creature, priority, script_priority, name);
}''')
row('00911f80','''void CAIStateGroup_FireflyWander::Update()
{
    if (!PeekWorld().PeekGameTimeManager().IsDay()) {
        C3DVector target = StartPos;
        CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        if (hero && !hero->IsDead()) {
            CThingAICreature& me = GetCreature();
            C3DVector toHero = me.PeekInitialPos() - hero->GetPos();
            CThingAICreature& self = GetCreature();
            C3DVector toHome = self.PeekInitialPos() - self.GetPos();
            if (toHome.X * toHome.X + toHome.Y * toHome.Y > 196.0f)
                target = StartPos;
            else if (toHero.X * toHero.X + toHero.Y * toHero.Y < 100.0f)
                target = hero->GetPos();
        }
        C3DVector destination;
        if (!GetRandomFlightPos(target, 6.0f, destination, true)) {
            Terminate();
            return;
        }
        if (!GetCreature().DrawIsDrawable() && Random(GetPWorldSeed(), 100) <= 45) {
            GetCreature().SetAsDrawable(!GetCreature().DrawIsDrawable());
            CThingAICreature& lit = GetCreature();
            if (lit.HasTC(TCI_LIGHT))
                ((CTCLight&)lit.GetTC(TCI_LIGHT)).SetActive(lit.DrawIsDrawable());
        }
        AIAction_RandomFlyToPos(destination);
    } else if (GetCreature().DrawIsDrawable()) {
        GetCreature().SetAsDrawable(false);
        CTCLight* light;
        if (GetCreature().GetTC(TCI_LIGHT, &light))
            light->SetActive(false);
    }
}''','CAISTATEGROUPBASE_PEEK CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUPBASE_SPEECH CWORLD CGAMETIMEMANAGER CGAMETIMEMANAGER_ISDAY CPLAYERMANAGER PLAYER CTCLIGHT_ACTIVE_PASS27 CLIGHTDEF CRGBCOLOUR BASE_OBJECT CIVCOUNTEDPOINTER CTHING_LOADSINGLE CTHING_ISPLACED CTHING_DRAWABLE CTHINGCREATUREBASE_PEEKINITIALPOS','CPlayerManager CPlayer CThingPlayerCreature CWorld CGameTimeManager CTCLight',ROR+'''
inline unsigned long Random(unsigned long* seed, unsigned long range)
{
    *seed = *seed * 0x24a1 + 0x24df;
    *seed = GFROR13(*seed);
    return *seed % range;
}''')
row('009174f0','''bool CAIStateGroup_CleanWork::IsRunnable()
{
    return GetBuilding() != 0 && CWorld::GetFrame() > FrameToClean;
}''','CWORLD','CWorld')
row('00917db0','''CThingBuilding* CAIStateGroup_CleanWork::GetBuilding()
{
    CTCShopKeeper* shop_keeper;
    if (GetCreature().GetTC(&shop_keeper)) {
        CTCShop* shop = shop_keeper->GetShopTC();
        if (shop == 0 || !shop->IsOpeningHours() || shop->m_bClosedDown)
            return 0;
    }
    return GetCreature().GetWorkBuilding();
}''','CTCSHOPKEEPER_SHOP CTHINGAICREATURE_HOMEBUILDING CTHINGAICREATURE_SAVE CTHINGAICREATURE_WORKBUILDING','CThingBuilding CTCShopKeeper','''inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }
class CTCShop { public:
    unsigned char _pad[0x50];
    unsigned char m_bClosedDown;                // +0x50
    bool IsOpeningHours() const;                    // 0x00773950
};''')
row('00920770','''void CAIStateGroup_CreatureIdleUnderground::Update()
{
    while (AIAction_DoNothing() == AI_ACTION_IN_PROGRESS) {
    }
    Terminate();
}''')
row('0095e790','''bool CAIStateGroup_BoastingCrowdMember::IsRunnable()
{
    CThingPlayerCreature* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCCreatureGroupBoastingCrowd* group;
    CTCBoastingCrowdControl* crowd;
    if (hero && !hero->IsDead() && hero->GetTC(TCI_BOASTING_CROWD_CONTROL, &crowd)) {
        if (crowd->GetCrowdGroup(*hero, &group) && group->IsActive() && group->AddNewMember(&GetCreature())) {
            CIntelligentPointer<CThing> boaster(&group->GetParentThing());
            PCrowdThing = boaster;
            return true;
        }
    }
    return false;
}''','CINTELLIGENTPOINTER_ASSIGN CQUESTMANAGER CTCBOASTINGCROWDCONTROL CROWD_STATE_PASS33 CPLAYERMANAGER PLAYER CMAINGAMECOMPONENT CMAINGAMECOMPONENT_PLAYERMANAGER CMAINGAMECOMPONENT_GETPLAYERMANAGER','CPlayer CPlayerManager CThingPlayerCreature CMainGameComponent CTCBoastingCrowdControl CTCCreatureGroupBoastingCrowd',CROWD)
row('009574d0','''void CAIStateGroup_MinionBehaviourGreetCreature::Update()
{
    if (IS_THING_ALIVE(PTarget) && AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PTarget, 11, 0.013888889f) == AI_ACTION_FINISHED) {
        CCharString animation("STANDARD_WAVE");
        EAIActionReturn result = AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), animation, 0.0f,
                CSoundPair(), false, true, false, 0, 0), false);
        if (result != AI_ACTION_FINISHED) {
            Terminate();
            return;
        }
    }
    Terminate();
}''',' '.join(ACT)+' IS_THING_ALIVE CINTELLIGENTPOINTER_COMPARE_NULL_INT CINTELLIGENTPOINTER_COPY CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUPBASE_PERFORMACTION','ThingAlive '+' '.join(ACI))
row('009575c0','''bool CAIStateGroup_MinionBehaviourGreetCreature::IsRunnable()
{
    const CTCTargetingBase* targeting;
    if (GetCreature().PeekTC(TCI_TARGETING, &targeting)) {
        CThing* other = targeting->GetPBestCreatureForInteractionType((ECreatureInteractionType)1);
        if (other != 0 && NCreatureAI::IsAwareOfThing(&GetCreature(), other, false)) {
            PTarget = CIntelligentPointer<const CThing>(other);
            return true;
        }
    }
    return false;
}''','CINTELLIGENTPOINTER_ASSIGN','CTCTargetingBase NCreatureAI')
row('00958000','''void CAIStateGroup_MinionReactToBurglary::Update()
{
    AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PBurglar, 35, 0.013888889f) == AI_ACTION_FINISHED &&
        AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), "ST_SURPRISED", CSoundPair(43, 43), false, true, false, 0, 0));
    Terminate();
}''',' '.join(ACT)+' CINTELLIGENTPOINTER_COPY CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUPBASE_PERFORMACTION_NOWAIT CSOUNDPAIR_ORIGINAL_CTORS',' '.join(ACI))
row('00957f20','''bool CAIStateGroup_MinionReactToBurglary::IsRunnable()
{
    long start;
    long end;
    GetCreature().GetSleepTimes(start, end);
    bool sleep_time = GetWorld().PeekGameTimeManager().IsTimeBetween(start, end);
    CThingBuilding* home = GetCreature().GetHomeBuilding();
    if (sleep_time && home != 0) {
        const CThing* player = GetWorld().PeekMyPlayer()->PeekPControlledCreature();
        if (player != 0 && !player->IsDead() && NCreatureAI::IsAwareOfThing(&GetCreature(), player, false) && home->IsPointInside(player->GetPos())) {
            CIntelligentPointer<const CThing> burglar(player);
            PBurglar = burglar;
            return true;
        }
    }
    return false;
}''','CINTELLIGENTPOINTER_CTOR_OUTOFLINE CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE CGAMETIMEMANAGER CGAMETIMEMANAGER_ISTIMEBETWEEN CWORLD PLAYER CTHINGAICREATURE_SLEEPTIMES CTHINGAICREATURE_HOMEBUILDING CAISTATEGROUPBASE_GOTOBED_WORLD','CThingBuilding CGameTimeManager CWorld CPlayer CThingPlayerCreature NCreatureAI','inline CThingBuilding* CThingAICreature::GetHomeBuilding() const { return HomeBuilding.Get(); }')
row('00937da0','''void CAIStateGroup_MinionReactToEnemy::Update()
{
    for (;;) {
        if (!IS_THING_ALIVE(PEnemy))
            break;
        if (!NCreatureAI::IsToAttackTarget(&GetCreature(), PEnemy.Get()))
            break;
        float distance_squared = GetDistanceSquaredXY(GetCreature(), *PEnemy.Get());
        if (distance_squared < 25.0f) {
            C3DVector away = GetCreature().PeekPos() - PEnemy.Get()->PeekPos();
            away.AccurateNormalise();
            away *= 2.4f;
            bool arrived;
            if (AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, GetCreature().PeekPos() + away, 0.5f, arrived, AI_MOVEMENT_WALKING, true, false, true, 0,
                                            true, 0.0f) != AI_ACTION_FINISHED)
                break;
        }
        if (!IS_THING_ALIVE(PEnemy))
            break;
        EAIActionReturn result = AIAction_LookAtThing(ACTION_REPEAT_CALLBACK, PEnemy, 11, 0.0027777f);
        if (result != AI_ACTION_IN_PROGRESS && result != AI_ACTION_FINISHED)
            break;
    }
    Terminate();
}''','IS_THING_ALIVE CINTELLIGENTPOINTER_COMPARE_NULL_INT CINTELLIGENTPOINTER_CONVERT_MUTABLE CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUPBASE_MOVETOPOSPROXIMITY NCREATUREAI_WASP_ATTACK_PASS23','ThingAlive NCreatureAI','''inline float GetDistanceSquaredXY(const CThing& a, const CThing& b)
{
    const C3DVector& posB = b.GetPos();
    const C3DVector& posA = a.GetPos();
    float dx = posA.X - posB.X;
    float dy = posA.Y - posB.Y;
    return dx * dx + dy * dy;
}''')
row('00937f70','''bool CAIStateGroup_MinionReactToEnemy::IsRunnable()
{
    const CTCTargetingBase* targeting;
    if (GetCreature().PeekTC(TCI_TARGETING, &targeting)) {
        CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
        if (enemy != 0 && !enemy->IsDead() && NCreatureAI::IsAwareOfThing(&GetCreature(), enemy, false)) {
            PEnemy = enemy;
            return true;
        }
    }
    return false;
}''','CINTELLIGENTPOINTER_ASSIGN TARGET_CREATURE_POINTER_OWNER_PASS32 CINTELLIGENTPOINTER_FORCEINLINE_CTOR','CTCTargetingBase NCreatureAI')
row('00937d20','''bool CAIStateGroup_MinionReactToUnconsciousPerson::IsRunnable()
{
    CThingCreatureBase* person;
    if (GetCreature().GetProperty() == 3)
        person = FindUnconsciousPerson();
    else
        person = FindUndiscoveredUnconsciousPerson();
    if (person != 0 && !person->IsDead()) {
        PUnconsciousPerson = CIntelligentPointer<CThingCreatureBase>(person);
        return true;
    }
    return false;
}''','CINTELLIGENTPOINTER_ASSIGN TARGET_CREATURE_POINTER_OWNER_PASS32 ')

PA=' '.join(ACT); PI=' '.join(ACI)
row('0095e870','''bool CAIStateGroup_BoastingCrowdMember::IsStillValid() const
{
    const CTCCreatureGroupBoastingCrowd* crowd;
    return IS_THING_ALIVE(PCrowdThing.Get()) && PCrowdThing.Get()->PeekTC(TCI_CREATURE_GROUP_BOASTING_CROWD, &crowd)
        && crowd->IsActive() && IS_THING_ALIVE(crowd->PeekPHero());
}''','IS_THING_ALIVE CQUESTMANAGER CTCBOASTINGCROWDCONTROL CROWD_STATE_PASS33','ThingAlive CQuestManager CTCCreatureGroupBoastingCrowd',CROWD+HERO)
row('0095ebf0','''void CAIStateGroup_BoastingCrowdMember::OnReplace()
{
    if (PCrowdThing.Get() != 0 && !PCrowdThing.Get()->IsDead()) {
        CThing* boaster = PCrowdThing.Get();
        if (boaster->HasTC(TCI_CREATURE_GROUP_BOASTING_CROWD)) {
            CTCCreatureGroupBoastingCrowd& crowd = static_cast<CTCCreatureGroupBoastingCrowd&>(boaster->GetTC(TCI_CREATURE_GROUP_BOASTING_CROWD));
            crowd.RemoveMember(&GetCreature());
        }
    }
}''','CQUESTMANAGER CTCBOASTINGCROWDCONTROL','CQuestManager CTCCreatureGroupBoastingCrowd')
row('0095e900','''void CAIStateGroup_BoastingCrowdMember::Update()
{
    if (IsStillValid()) {
        CTCCreatureGroupBoastingCrowd* crowd = 0;
        PCrowdThing->GetTC(TCI_CREATURE_GROUP_BOASTING_CROWD, &crowd);
        CThing* hero = crowd->PeekPHero();
        if (hero && !hero->IsDead()) {
            bool moving = false;
            bool first = true;
            C3DVector heroPos = hero->GetPos();
            C3DVector dest;
            for (;;) {
                EAIActionReturn result;
                if (first || !crowd->CurrentStateIsOffPodiumType()) {
                    C3DVector delta = hero->GetPos() - heroPos;
                    if (first || Get2DLength(delta) > 2.5f) {
                        first = false;
                        const CTCCreatureNavigation* nav = 0;
                        CAIBrain* brain = PBrain;
                        brain->GetCreature().PeekTC(TCI_NAVIGATION, &nav);
                        CThingAICreature& creature = brain->GetCreature();
                        C3DVector away = creature.GetPos() - hero->GetPos();
                        C3DVector directed;
                        if (nav->GetNearbyDirectedPosition(hero->GetPos(), 7.0f, away, 0.33333334f, directed)) {
                            heroPos = hero->GetPos();
                            if ((GetCreature().GetPos() - directed).GetMagnitude() > 4.0f
                                && nav->GetNearbyWanderPosition(directed,
                                       (GFFloatRandom(0.7f, GetPWorldSeed()) + 0.3f) * 3.0f, dest, false))
                                moving = true;
                            else
                                moving = false;
                        }
                    }
                }
                if (moving) {
                    bool walking;
                    result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, dest, 1.0f, walking, AI_MOVEMENT_RUNNING, true, true,
                                                         true, 0, true, 0.0f);
                    if (result == AI_ACTION_FINISHED) {
                        moving = false;
                        continue;
                    }
                } else
                    result = AIAction_LookAtThing(ACTION_REPEAT_CALLBACK, CIntelligentPointer<const CThing>(hero), 1,
                                                  0.0027777f);
                if (result != AI_ACTION_IN_PROGRESS && result != AI_ACTION_FINISHED)
                    break;
            }
        }
    }
    Terminate();
}''','CQUESTMANAGER CTCBOASTINGCROWDCONTROL CROWD_STATE_PASS33 CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUPBASE_MOVETOPOSPROXIMITY','CQuestManager CTCCreatureGroupBoastingCrowd',HERO.strip()+'''
class CTCCreatureNavigation : public CTCBase { public:                  // interface 7
    bool GetNearbyDirectedPosition(const C3DVector& from, float distance, const C3DVector& direction, float spread, C3DVector& out) const;     // 0x006CB780
    bool GetNearbyWanderPosition(const C3DVector& from, float radius, C3DVector& out, bool flag) const;   // 0x006CB6E0
};
float __fastcall GFFloatRandom(float range, unsigned long* seed);    // 0x004978A0
inline float Get2DLength(const C3DVector& v) { return (float)sqrt(v.X * v.X + v.Y * v.Y); }   // Fidelity: scaffolding, not retail; the length on the ground''')
row('00902849','''EReactionSpeechType CAIStateGroup_MinionBehaviourSad::GetLeafConfrontationSpeech() const
{
    return (EReactionSpeechType)42;
}''')
row('0096f010','''void CAIStateGroup_MinionBehaviourSad::InitLeaf()
{
    Mourning = false;
    WasMourning = false;
    NextSpeakTime = 0.0f;
}''')
row('0096f020','''void CAIStateGroup_MinionBehaviourSad::OnActivateLeaf()
{
    GetCreatureModeManager()->AddMode(20);
}''','CTCCREATUREMODEMANAGER CAISTATEGROUPBEHAVIOURBASE_LEAF','CTCCreatureModeManager')
row('0096f030','''void CAIStateGroup_MinionBehaviourSad::CleanupLeaf()
{
    GetCreatureModeManager()->RemoveMode(20);
    Mourning = false;
}''','CTCCREATUREMODEMANAGER CAISTATEGROUPBEHAVIOURBASE_LEAF','CTCCreatureModeManager')
row('0096f050','''void CAIStateGroup_MinionBehaviourSad::Update()
{
    if (IS_THING_ALIVE(PSadBecauseOfThing)) {
        bool reached;
        if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, PSadBecauseOfThing, 1.5f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) != AI_ACTION_FINISHED) {
            Terminate();
            return;
        }
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PSadBecauseOfThing, 0x11, 0.0027777f) != AI_ACTION_FINISHED) {
            Terminate();
            return;
        }
        if (!WasMourning) {
            WasMourning = true;
            CCharString animation("DROP_TO_KNEES");
            AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), animation, CSoundPair(), false, true, false, 0, 0));
        }
        UpdateEmote();
    }
}''',PA+' IS_THING_ALIVE CINTELLIGENTPOINTER_COMPARE_NULL_INT CINTELLIGENTPOINTER_COPY CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUPBASE_PERFORMACTION_NOWAIT CAISTATEGROUPBEHAVIOURBASE_UPDATEEMOTE','ThingAlive '+PI)
row('0096f180','''bool CAIStateGroup_MinionBehaviourSad::FoundDeadSpouse()
{
    CThing* spouse;
    bool found;
    {
        const C3DVector& pos = GetCreature().GetPos();
        long x = (long)pos.X;
        long y = (long)pos.Y;
        C2DBoxI box;
        box.MinX = x - 5;
        box.MinY = y - 5;
        box.MaxX = x + 5;
        box.MaxY = y + 5;
        CThingFilter_IsRelatedTo filter(GetCreature());
        CThingSearchTools& tools = GetWorld().GetThingSearchTools();
        found = tools.GetPFirstThingInRoughArea(box, filter, (const CThingDeadCreature**)&spouse);
    }
    if (found) {
        PSadBecauseOfThing = spouse;
        return true;
    }
    return false;
}''','CINTELLIGENTPOINTER_ASSIGN CAISTATEGROUPBASE_GOTOBED_WORLD CWORLD','CWorld','''class C2DBoxI { public: long MinX, MinY, MaxX, MaxY; };
class CThingDeadCreature;
class CThingFilter_IsRelatedTo { public:
    CThingFilter_IsRelatedTo(const CThing& thing) : Thing(thing) { }     // ??0CThingFilter_IsRelatedTo@@QAE@ABVCThing@@@Z (both PDBs), expanded here
private:
    const CThing& Thing;
};
class CThingSearchTools { public:
    template <class TFilter, class T> bool GetPFirstThingInRoughArea(const C2DBoxI& box, const TFilter& filter, T** ppThing) const;   // 0x0096F260
};''')
row('0096f240','''bool CAIStateGroup_MinionBehaviourSad::IsRunnableLeaf()
{
    if (!Mourning) {
        if (FoundDeadSpouse())
            Mourning = true;
    }
    return Mourning;
}''')
VM='''class CTCVillage { public:
    %s
};
class CTCVillageMember : public CTCBase { public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_VILLAGE_MEMBER; }
    CTCVillage* GetPVillage() const;            // 0x007EE540
};'''
VMU=VM.replace('    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_VILLAGE_MEMBER; }\n','')
row('0090fc50','''bool CAIStateGroup_MinionSitAtSchool::InitCreaturePosition()
{
    if (GetCreature().HasTC(TCI_VILLAGE_MEMBER)) {
        return static_cast<CTCVillageMember&>(GetCreature().GetTC(TCI_VILLAGE_MEMBER)).GetPVillage()->IsSchoolTime()
            && GetCreature().AutoPlaceNearBuilding(GetCreature().GetWorkBuilding(), 5.0f);
    }
    return false;
}''','CTHINGAICREATURE_HOMEBUILDING CTHINGAICREATURE_SAVE CTHINGAICREATURE_WORKBUILDING ','CThingBuilding',VMU%'bool IsSchoolTime() const;                  // 0x00658A35'+'\ninline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }')
row('0090fcd0','''bool CAIStateGroup_MinionSitAtSchool::IsStateGroupStillValid() const
{
    const CTCVillageMember* member;
    return GetCreature().PeekTC(TCI_VILLAGE_MEMBER, &member) && member->GetPVillage();
}''','','','''class CTCVillage;
class CTCVillageMember : public CTCBase { public: CTCVillage* GetPVillage() const; };   // 0x007EE540''')
row('0090fd20','''bool CAIStateGroup_MinionSitAtSchool::IsRunnable()
{
    CTCVillageMember* member;
    return GetCreature().GetTC(TCI_VILLAGE_MEMBER, &member)
        && member->GetPVillage() != 0
        && member->GetPVillage()->IsTimeToGoToSchool(&GetCreature(), GetWorld(), true)
        && CAIStateGroup_MinionSitOnSeatBase::IsRunnable();
}''','CAISTATEGROUPBASE_GOTOBED_WORLD','',VMU%'bool IsTimeToGoToSchool(CThingAICreature*, const CWorld&, bool);   // 0x0065A8EE')
row('0090f7a0','''bool CAIStateGroup_MinionSitAtSchool::GetPOwnerObject(CThing** out)
{
    CThing* owner = GetCreature().GetWorkBuilding();
    if (owner != 0) {
        *out = owner;
        return true;
    }
    return false;
}''','CTHINGAICREATURE_HOMEBUILDING CTHINGAICREATURE_SAVE CTHINGAICREATURE_WORKBUILDING','CThingBuilding','inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }')
row('0090f7d0','''NCreatureMode::CModeSitBase* CAIStateGroup_MinionSitAtSchool::AllocChairSittingMode() const
{
    unsigned long choice = GFRandom(2, GetPWorldSeed());
    NCreatureMode::CModeSitBase* mode = 0;
    switch (choice) {
    case 0:
        mode = new NCreatureMode::CModeSitChairStudious(GetCreature());
        break;
    case 1:
        mode = CAIStateGroup_UsesSeat::AllocChairSittingMode();
        break;
    }
    return mode;
}''','','',ROR+'''
inline unsigned long GFRandom(unsigned long range, unsigned long* seed)
{
    *seed = *seed * 0x24A1 + 0x24DF;
    *seed = GFROR13(*seed);
    return *seed % range;
}
namespace NCreatureMode {
class CModeSitBase { public:
    virtual ~CModeSitBase();
};
class CModeSitChairStudious : public CModeSitBase { public:     // 0x48 bytes
    CModeSitChairStudious(CThing& thing);               // 0x00910830
    unsigned char _pad04[0x48 - 0x04];
};
}''')
row('0090fdb0','''void CAIStateGroup_MinionSitAtSchool::Update()
{
    CTCVillageMember* member;
    GetCreature().GetTC(TCI_VILLAGE_MEMBER, &member);
    float startTime;
    float endTime;
    member->GetPVillage()->GetSchoolTimes(startTime, endTime);
    float now = PeekWorld().PTimeOfDay->Now;
    unsigned long* seed = GetPWorldSeed();
    *seed = *seed * 0x24A1U + 0x24DFU;
    *seed = GFROR13(*seed);
    unsigned long stagger = *seed & 3;
    endTime = (float)stagger * PeekWorld().PTimeOfDay->StaggerStep + endTime;
    if (endTime > 1.0f)
        endTime = endTime - 1.0f;
    EMovementType movement = AI_MOVEMENT_RUNNING;
    CThing* seat = PSeat.Get();
    if (seat && !seat->IsDead()) {
        const CThing* creature = &GetCreature();
        const CThing* item = PSeat.Get();
        if ((item->GetPos() - creature->GetPos()).GetMagnitude() < 10.0f)
            movement = AI_MOVEMENT_WALKING;
    }
    if (MoveToSeat(movement) && SitInSeat()) {
        long nextHand = CWorld::GetFrame() + RandomBelow(GetPWorldSeed(), CMainGameComponent::GetConstantFPS() * 40);
        while (AIAction_DoNothing() == 4) {
            float time = PeekWorld().PTimeOfDay->Now;
            bool over;
            if (endTime > now)
                over = time > endTime || time < now;
            else
                over = time > endTime && time < now;
            if (over && RandomBelow(GetPWorldSeed(), CMainGameComponent::GetConstantFPS() * 5) == 0)
                break;
            if (CWorld::GetFrame() > nextHand && member->GetPVillage()->LessonOn) {
                AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), "ST_SEATED_CHAIR_RAISE_HAND", CSoundPair(),
                    false, true, false, 0, 0), false);
                nextHand = CWorld::GetFrame() + RandomBelow(GetPWorldSeed(), CMainGameComponent::GetConstantFPS() * 40);
            }
        }
        GetUpFromSeat();
    }
    Terminate();
}''',PA+' CAISTATEGROUPBASE_PEEK CAISTATEGROUPBASE_PERFORMACTION',PI+' CThingObject','''class CTCVillage { public:
    unsigned char _pad[0xbc];
    bool LessonOn;                              // +0xBC
    bool GetSchoolTimes(float& start, float& end) const;   // 0x00658ACB
};
class CTCVillageMember : public CTCBase { public: CTCVillage* GetPVillage() const; };   // 0x007EE540
struct CTimeOfDay {
    unsigned char _pad[0x08];
    float Now;                                  // +0x08
    unsigned char _pad0c[4];
    float StaggerStep;                          // +0x10
};
class CWorld { public:
    unsigned char _pad[0x1c];
    CTimeOfDay* PTimeOfDay;                     // +0x1c
    static long __fastcall GetFrame();                // 0x0049D870
};
'''+ROR+'''
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
inline unsigned long RandomBelow(unsigned long* seed, unsigned long range)   // Fidelity: scaffolding, not retail; a random number below range
{
    *seed = *seed * 0x24A1U + 0x24DFU;
    *seed = GFROR13(*seed);
    return range ? *seed % range : 0;
}''')
row('00920990','''void CAIStateGroup_CreatureSeekEnemyUnderground::OnActivate()
{
    PEnemy = CIntelligentPointer<const CThing>(0);
    RisePos = GetCreature().GetPos();
    CAIStateGroup_CreatureIdleUnderground::OnActivate();
}''','CINTELLIGENTPOINTER_ASSIGN CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IDLE_BASE CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_ALLOC_DECLS CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_OVERRIDES CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IMPLICIT_CTOR','CAIStateGroup_CreatureSeekEnemyUnderground')
row('0091c130','''void CAIStateGroup_NymphFloatAround::OnReplace()
{
    CBrainOutput output;
    if (IS_THING_ALIVE(LimboEffect)) {
        LimboEffect.Get()->Kill(true);
        LimboEffect = 0;
    }
    CTCNymph* nymph;
    if (GetCreature().GetTC(TCI_NYMPH, &nymph))
        nymph->StopFlyingAround(-1);
}''','IS_THING_ALIVE CINTELLIGENTPOINTER_COMPARE_NULL_INT CINTELLIGENTPOINTER_ASSIGN CCREATUREACTIONBASE CCOUNTEDPOINTER CBRAINOUTPUT_ONLY CTCNYMPH NYMPH_ATTACK_PASS27 EPIC_SPELL_FRAME_PASS31','ThingAlive CCountedPointer CCreatureActionBase campfire_types CTCNymph')
row('0091c3d0','''inline void CTCNymph::ClearReadyToAttackFlags()       // ?ClearReadyToAttackFlags@CTCNymph@@QAEXXZ (both PDBs), expanded here
{
    CanAttack = false;
    ReadyToAttack = false;
}
void CAIStateGroup_NymphFloatAround::Update()
{
    CTCNymph* nymph;
    GetCreature().GetTC(TCI_NYMPH, &nymph);
    nymph->ClearReadyToAttackFlags();
    nymph->ClearTarget();
    if (!nymph->IsFlyingAround()) {
        if (nymph->GetHasBeenInLimbo()) {
            if (AIAction_PerformActionAndWait(CCreatureAction_NymphTeleportIntoLimbo(GetCreature()), false) != AI_ACTION_FINISHED) {
                Terminate();
                return;
            }
        } else
            nymph->StartFlyingAround(0);
    }
    long frame = GetWorld().GetFrame();
    while (!nymph->IsReadyToAttack()) {
        nymph->CheckIfCanAttack(frame);
        if (IsStopping() || !nymph->IsFlyingAround()) {
            Terminate();
            return;
        }
        PBrain->SuspendSuspendableProcess();
    }
    nymph->StopFlyingAround(-1);
    if (nymph->GetTarget()) {
        const CThing* creature = &GetCreature();
        const CThing* target = nymph->GetTarget();
        const C3DVector& from = creature->GetPos();
        const C3DVector& to = target->GetPos();
        C3DVector direction(to.X - from.X, to.Y - from.Y, 0.0f);
        if (direction.X * direction.X + direction.Y * direction.Y > 1.0f) {
            direction.Normalise();
            GetCreature().GetPhysicsTC()->SetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), direction));
        }
    }
    Terminate();
}''',ACN+' BASE_OBJECT CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_VIRTUAL_MODEL CTCNYMPH_FLOATAROUND NYMPH_ATTACK_PASS27 CRIGHTHANDEDSET CRIGHTHANDEDSET_CTOR_INLINE CINTELLIGENTPOINTER_ASSIGN CAISTATEGROUPBASE_GOTOBED_WORLD CAISTATEGROUPBASE_PERFORMACTION CAIBRAIN_SUSPENDABLE_BASE CTCPHYSICSBASE CWORLD','CCountedPointer CCreatureActionBase CCombatActionBase CCreatureAction_NymphTeleportIntoLimbo CTCNymph CWorld CTCPhysicsBase CRightHandedSet')
row('00969ae0','''void CAIStateGroup_SleepOnFloor::OnReplace()
{
    CTCSinglePersonOccupiable* point;
    PSleepPoint.Get()->GetTC(TCI_SINGLE_PERSON_OCCUPIABLE, &point);
    CThingCreatureBase* creature = &GetCreature();
    if (point->GetOccupier() == creature)
        point->SetOccupier(0);
    PSleepPoint = CIntelligentPointer<CThing>(0);
    if (Asleep) {
        CCreatureAction_PlayAnimation action(GetCreature(), "ST_SLEEP_ON_FLOOR_OUTOF", CSoundPair(), false, true, false, 0, 0);
        const CCreatureActionBase& base = action;
        CBrainOutput output;
        if (GetCreature().IsFreeToPerformAction(base)) {
            output.SetAsPerformAction(base);
            PBrain->SetOutput(output);
        }
        CTCCreatureModeManager* modes;
        GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RemoveMode(0xd);
    }
}''',PA+' CINTELLIGENTPOINTER_ASSIGN CCOUNTEDPOINTER CBRAINOUTPUT_ONLY CAIBRAIN_SETOUTPUT CTCSINGLEPERSONOCCUPIABLE CTCCREATUREMODEMANAGER','CCountedPointer '+PI+' campfire_types CTCSinglePersonOccupiable CTCCreatureModeManager')
row('00969cb0','''void CAIStateGroup_SleepOnFloor::Update()
{
    bool reached;
    if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, PSleepPoint, 1.0f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) == AI_ACTION_FINISHED) {
        if (AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), "ST_SLEEP_ON_FLOOR_INTO", CSoundPair(),
                false, true, false, 0, 0)) == AI_ACTION_FINISHED) {
            CTCCreatureModeManager* modes;
            GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
            modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeSleepBed(GetCreature(),
                "ST_SLEEP_ON_FLOOR_IDLE", "")));
            Asleep = true;
            while (!IsStopping())
                AIAction_DoNothing();
        }
    }
    Terminate();
}''',PA+' CINTELLIGENTPOINTER_CONVERT_MUTABLE CCOUNTEDPOINTER CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUPBASE_PERFORMACTION_NOWAIT CTCCREATUREMODEMANAGER CTCCREATUREMODEMANAGER_ADDMODEPOINTER','CCountedPointer '+PI+' CTCCreatureModeManager','''namespace NCreatureMode {
class CModeSleepBed : public CTCCreatureModeManager::CModeBase { public:              // 0x34 bytes, vtable 0x01275760
    CModeSleepBed(CThing& thing, const CCharString& sleepAnimName, const CCharString& group);   // 0x0084B7C0 (Ego_r / FableWin)
    virtual unsigned long GetType() const;
    unsigned char _body[0x34 - 0x1c];
};
}''')
WB='inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }\n'
row('009167f0','''bool CAIStateGroup_StayNearSchool::IsRunnable()
{
    CThingBuilding* school = GetCreature().GetWorkBuilding();
    if (school && GetCreature().HasTC(TCI_VILLAGE_MEMBER)) {
        CTCVillageMember& member = static_cast<CTCVillageMember&>(GetCreature().GetTC(TCI_VILLAGE_MEMBER));
        if (member.GetPVillage() && IsInSchoolHours()) {
            CDefPointer<const CSimBuildingDef> def = school->PeekPSimDefinition();
            if (def.Get()) {
                if (def->Property & 4) {
                    bool stay = !IsNearSchool(*school, GetCreature());
                    return stay;
                }
            }
        }
    }
    return false;
}''','CTHINGAICREATURE_HOMEBUILDING CTHINGAICREATURE_SAVE CTHINGAICREATURE_WORKBUILDING CTHINGBUILDING_PEEKSIMDEF CSIMBUILDINGDEF CDEFPOINTER_RELEASE_SELFDELETING_POINTEE CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES','CDefPointer CSimBuildingDef CThingBuilding','''class CTCVillage;
class CTCVillageMember : public CTCBase { public: CTCVillage* GetPVillage() const; };   // 0x007EE540
'''+WB+'''FABLE_FORCEINLINE bool IsNearSchool(const CThing& school, const CThing& kid)   // Fidelity: scaffolding, not retail; within 20 units on the ground
{
    const C3DVector& schoolPos = school.GetPos();
    const C3DVector& kidPos = kid.GetPos();
    float x = kidPos.X - schoolPos.X;
    float y = kidPos.Y - schoolPos.Y;
    return x * x + y * y < 400.0f;
}''')
row('00916910','''void CAIStateGroup_StayNearSchool::Update()
{
    CThing* school = GetCreature().GetWorkBuilding();
    if (school && !school->IsDead() && IsInSchoolHours()) {
        EAIActionReturn result;
        do {
            CThing* current = GetCreature().GetWorkBuilding();
            CTCVillageMember* member;
            if (!current || current->IsDead() || !GetCreature().GetTC(TCI_VILLAGE_MEMBER, &member)
                    || !member->GetPVillage()
                    || !member->GetPVillage()->IsSchoolTime()) {
                Terminate();
                return;
            }
            CThing* target = GetCreature().GetWorkBuilding();
            bool reached;
            result = AIAction_MoveToThingProximity(ACTION_REPEAT_CALLBACK, target, 15.0f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f);
        } while (result == AI_ACTION_IN_PROGRESS);
        return;
    }
    Terminate();
}''','CTHINGAICREATURE_HOMEBUILDING CTHINGAICREATURE_SAVE CTHINGAICREATURE_WORKBUILDING CAISTATEGROUPBASE_AIACTIONS','CThingBuilding',VMU%'bool IsSchoolTime() const;                  // 0x00658A35'+'\n'+WB)
print(len(done),done)
