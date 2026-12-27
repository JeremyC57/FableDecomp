import re,glob,os
exec(open(os.environ['L']+'/v12/sh/gen4.py').read().split('N=')[0])
def rd(a): return open(glob.glob(H+'*/*/*_%s.cpp'%a)[0],encoding='latin-1').read().replace('\r','')
def put(a,pre,body): 
    s=rd(a); c=com(s)
    if 'Leaf:' not in c: raise SystemExit(a)
    open(D+a+'.cpp','w',encoding='latin-1').write(c+'\n'+pre+body)
SH='#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES\n'; I='#include "engine/%s.h"\n'; G='NThingShot_CTCShotDefinition'
SZ='#pragma optimize("y", off)\n#pragma optimize("s", on)\n'
put('007befb0',SH+''.join('#define FABLE_RETAIL_%s\n'%x for x in ('CWORLD','CMAINGAMECOMPONENT'))+I%(G+'Base')+I%'CWorld'+I%'CMainGameComponent'+'float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0\n','''
float NThingShot::CTCShotDefinitionBase::GetInitialVelocity() const
{
    float speed = PShotDef->Speed / CMainGameComponent::GetConstantFPS();
    return ((0.5f - GFFloatRandom(1.0f, GetWorld().GetWorldSeed())) * 0.4f + 1.0f) * speed;
}
''')
put('007bedd0',SH+I%(G+'Base'),'''
C3DVector NThingShot::CTCShotDefinitionBase::GetShootAtPos() const
{
    return reinterpret_cast<const C3DVector&>(TargetPos);   // stored without alignment, +0x51
}
''')
put('007bbe24',SH+I%(G+'TearInGround'),'''
#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionTearInGround::OnPassingTarget()
{
    SetDieInSeconds(2.0f);
}
''')
put('007bbb36',SH+I%(G+'SpreadShotProjectile'),'\n'+'''#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionQueenHornetShot::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing)
{
    CTCShotDefinitionBase::OnCollision(type, position, normal, thing);
}
''')
put('007bf350',SH+'#define FABLE_RETAIL_CTHING_GETTC_EXPANDED\n#define FABLE_RETAIL_IS_THING_ALIVE\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT\n'+I%(G+'Base')+I%'CTCObjectAugmentations'+I%'ThingAlive','''
void NThingShot::CTCShotDefinitionBase::OnRemove()
{
    CTCObjectAugmentations* augmentations;
    if (ParentThing->GetTC(TCI_OBJECT_AUGMENTATIONS, &augmentations))
        augmentations->StopTrailEffect();
    if (IS_THING_ALIVE(PEffect))
        PEffect->Kill(true);
}
''')
put('007bdcfc',SH+'#define FABLE_RETAIL_CTHING_GETTC_EXPANDED\n#define FABLE_RETAIL_STLP_BITSET_TEST_DECL\n#define FABLE_RETAIL_IS_THING_ALIVE\n'+I%(G+'MultiArrow')+I%'CTCMultiArrow'+'template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 (CThing*)\n','\n'+SZ+'''float NThingShot::CTCShotDefinitionMultiArrow::GetShotDamage() const
{
    float multiplier = 1.0f;
    if (IS_THING_ALIVE<CThing*>(GetPShooter())) {
        CTCMultiArrow* multi_arrow;
        if (GetPShooter()->GetTC(TCI_MULTI_ARROW, &multi_arrow))
            multiplier = multi_arrow->GetPerArrowDamageMultiplier();
    }
    return CTCShotDefinitionBase::GetShotDamage() * multiplier;
}
''')
FX=['CARRAY_PUSHBACK_NOINLINE','STLP_VECTOR_OVERFLOW_OUTOFLINE','CPARTICLEUPDATEPARAMETERS_CTOR_OUTOFLINE','CTHING_GETTCDRIVER','CINTELLIGENTPOINTER_ASSIGN','CTCPHYSICSBASE','CTCDPARTICLEEMITTER_FULL','IS_THING_ALIVE','IS_THING_ALIVE_THING_SPEED_OWNER']
def fx(a,c,extra=()):
    s=rd(a); i=s.index('\nvoid NThingShot::'); body=s[i:]
    body=body.replace('PShotDef->AttachedContinuousEffect','GetShotDef().AttachedContinuousEffect')
    put(a,SH+'#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N\n'*('Params' in s or 'parameters' in s)+''.join('#define FABLE_RETAIL_%s\n'%x for x in FX)+'class CRGBColour;\n'+I%(G+c)+I%'CTCPhysicsBase'+I%'CTCDParticleEmitter'+I%'CCRC'+I%'NParticleEngine_CParticleUpdateParameters'+I%'ThingAlive','\n'+SZ+body.lstrip('\n'))
fx('007be4e0','DrainLife'); fx('007be3e0','ForcePushBall'); fx('007be05c','DrainLife')
s=open(D+'007bdcfc.cpp').read(); s=s.replace('#include "engine/CTCMultiArrow.h"\n','').replace('template <class T> bool __fastcall IS','class CTCMultiArrow : public CTCBase { public:\n    float GetPerArrowDamageMultiplier() const;      // 0x007CBF50\n};\ntemplate <class T> bool __fastcall IS').replace('#define FABLE_RETAIL_IS_THING_ALIVE\n','').replace('#include "engine/ThingAlive.h"\n',''); open(D+'007bdcfc.cpp','w').write(s)
s=rd('007bde31'); i=s.index('#define FABLE_RETAIL_CTHING\n'); b=s[i:]
for x in ('CTCSHOTDEFINITIONBASE_MOVEMENT','CTCSHOTDEFINITIONBASE_ONHITBYMELEE'): b=b.replace('#define FABLE_RETAIL_%s\n'%x,'')
j=b.index('class CTCBurntEffect : public CTCBase {'); k=b.index('};\n',j)+3; b=b[:j]+b[k:].lstrip('\n')
j=b.index('namespace NThingShot {\nclass'); k=b.index('};\n',j)+3; b=b[:j]+b[k:].lstrip('\n'); b=b.rstrip(); assert b.endswith('}\n}'); b=b[:-2]+'\n'
b=b.replace('void CTCShotDefinitionFireballSpell::','void NThingShot::CTCShotDefinitionFireballSpell::').replace('engine/NThingShot_CTCShotDefinitionBase.h"\n','engine/NThingShot_CTCShotDefinitionFireballSpell.h"\n#include "engine/CTCBurntEffect.h"\n').replace('*PShooter.Get()','*GetPShooter()').replace('PShotDef->GetSubDef','GetShotDef().GetSubDef')
b=b.replace('\nvoid NThingShot','\n'+SZ+'void NThingShot',1); put('007bde31',SH,b)
s=open(D+'007bdcfc.cpp').read(); s=s.replace('        CTCMultiArrow* multi_arrow;','        const CTCMultiArrow* multi_arrow;').replace('GetPShooter()->GetTC(','GetPShooter()->PeekTC('); open(D+'007bdcfc.cpp','w').write(s)
s=open(D+'007bde31.cpp').read(); s=s.replace(SH,SH+'#define FABLE_RETAIL_CTC_BURNT_EFFECT_FLASH_PASS30\n#define FABLE_RETAIL_CTCBURNTEFFECT_RESET\n',1).replace('thing->GetTC(&burnt)','thing->GetTC(TCI_BURNT_EFFECT, &burnt)'); open(D+'007bde31.cpp','w').write(s)
SW='''CCHARSTRING CTHING CTCBASE CINTELLIGENTPOINTER DEF_CLASS_BASE C3DVECTOR CTHING_GETTC_EXPANDED STLP_BITSET_TEST_DECL CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGCREATUREBASE_SETATTACKEDBYCREATURE CTCENTITYEVENTS CTCENTITYEVENTS_ADDEVENT CHITPARAMETERS_CTOR
CDEFINITIONMANAGER CDEFINITIONMANAGER_GETDEF_NAME_BODY CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26 CDEFPOINTER_SETDYNAMICCAST_REREAD CRESOURCELIST CGAMEDEFINITIONMANAGER CMESSAGEEVENTMANAGER_ADDFROMDEF CWORLD CWORLD_MESSAGEEVENTMANAGER CTCDPARTICLEEMITTER_FULL CTCPERCEIVETHING CTCPERCEIVETHING_ALERTNEARBY_PASS24
CTCSPECIALABILITIES_FULL CTCSPECIALABILITIES_TURNCOAT C3DVECTOR_NORMALISE CCLASS'''.split()
put('007be0f9',SH+''.join('#define FABLE_RETAIL_%s\n'%x for x in SW)+'#include "fable_string.h"\nclass CRGBColour;\n'+''.join(I%x for x in ('CThingCreatureBase','CTCForcePushed','CTCEntityEvents','NEntityEvents_CEventHitBy','CHitParameters','CGameDefinitionManager','CMessageEventDef','CMessageEventManager','CWorld','CTCPerceiveThing','CTCDParticleEmitter','CTCSpecialAbilities',G+'ForcePushBall'))+'template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 (CThing*)\n','\n'+SZ+'''void NThingShot::CTCShotDefinitionForcePushBall::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing)
{
    CThing* shooter = GetPShooter();
    if (shooter) {
        if (thing) {
            if (GetShotDef().PrimaryEffect)
                CTCDParticleEmitter::Create(GetShotDef().PrimaryEffect, position, false);
            if (thing->GetTypeFlags() & 8) {
                C3DVector shooter_pos = shooter->GetPos();
                C3DVector away = shooter_pos - thing->GetPos();
                away.Normalise();
                if (!thing->HasTC(TCI_FORCE_PUSHED)) {
                    CTCForcePushed* pushed;
                    {
                        CCharString name("CTCForcePushed");
                        pushed = static_cast<CTCForcePushed*>(thing->AddTC(name, false, 0));
                    }
                    CTCEntityEvents* events;
                    if (thing->GetTC(TCI_ENTITY_EVENTS, &events)) {
                        CHitParameters hit;
                        hit.SetThingHitting(*shooter);
                        events->AddEvent(new NEntityEvents::CEventHitBySpecialAbility(hit, HERO_ABILITY_FORCE_PUSH));
                    }
                    pushed->SetUpForcePush(-away, DistanceToPush, *shooter);
                }
                static_cast<CThingCreatureBase*>(thing)->SetAttackedByCreature(static_cast<CThingCreatureBase*>(shooter));
                CDefPointer<const CMessageEventDef> def;
                bool found;
                {
                    CCharString name("STANDARD_MESSAGE_EVENT_ATTACK");
                    found = CGameDefinitionManager::Get().GetDef(name, &def);
                }
                if (found) {
                    CMessageEventManager& manager = GetWorld().GetMessageEventManager();
                    manager.AddMessage(*def, thing->GetPos(), shooter, thing, 1);
                }
                CTCPerceiveThing* perceive;
                if (thing->GetTC(TCI_PERCEIVE_THING, &perceive)) {
                    if (perceive->GetPerceivedThing() == shooter)
                        perceive->SetAsIndirectlyAwareOfPerceivedThing();
                }
            }
        }
        if (IS_THING_ALIVE(PEffect.Get()))
            CTCSpecialAbilities::FadeOrKillEffect(PEffect.Get());
        ParentThing->Kill(true);
    } else
        CTCShotDefinitionBase::OnCollision(type, position, normal, thing);
}
''')
for a in '007bdcfc 007be05c 007be3e0 007be4e0 007be0f9'.split():
    s=open(D+a+'.cpp',encoding='latin-1').read(); open(D+a+'.cpp','w',encoding='latin-1').write(s.rstrip('\n')+'\n#pragma optimize("", on)\n')


f=D+'007bde31.cpp'; s=open(f,encoding='latin-1').read(); open(f,'w',encoding='latin-1').write(s.replace(SH,SH+'#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER\n',1))
SW='''CCHARSTRING CTHING CTCBASE CINTELLIGENTPOINTER DEF_CLASS_BASE C3DVECTOR CTHING_GETTC_EXPANDED STLP_BITSET_TEST_DECL CCLASS CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGOBJECT_CREATE CTCTRAPBASE CWORLDMAP CWORLDMAP_HEIGHTZ CTCNYMPH_SUMMONED_IMMUNE_TO_TRAP CTHINGCREATUREBASE NYMPH_ATTACK_PASS27'''.split()
put('007bdb66',SH+''.join('#define FABLE_RETAIL_%s\n'%x for x in SW)+'#include "fable_string.h"\nclass CRGBColour;\n'+''.join(I%x for x in ('CThing','CThingObject','CThingCreatureBase','CTCNymph','CNymphDef','CTCTrapBase','CWorldMap',G+'NymphFun'))+'template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 (CThing*)\n','\n'+SZ+'''void NThingShot::CTCShotDefinitionNymphFun::OnCollision(ECollideType type, const C3DVector& pos, const C3DVector& normal, CThing* thing)
{
    if (!TrapCreated) {
        if (IS_THING_ALIVE(GetPShooter())) {
            CTCNymph* nymph;
            if (GetPShooter()->GetTC(TCI_NYMPH, &nymph)) {
                long trap_type = nymph->GetNymphDef().ShotTrapType;
                if (trap_type > 0) {
                    C3DVector trap_pos = pos;
                    if (IS_THING_ALIVE(thing) && (thing->GetTypeFlags() & 8)) {
                        trap_pos = thing->GetPos();
                        trap_pos.Z += 1.0f;
                        trap_pos.Z = GetWorldMap().GetHeightZBelowPos(trap_pos);
                    }
                    CThingObject* trap_thing;
                    {
                        CCharString script_name("");
                        long player_number = GetPShooter()->GetPlayerNumber();
                        trap_thing = CThingObject::Create(trap_type, trap_pos, player_number, 0, 0, script_name);
                    }
                    CTCTrapBase* trap;
                    trap_thing->GetTC(TCI_TRAP, &trap);
                    trap->SetThingAsImmune(*GetPShooter());
                    trap->ManualTrigger();
                    CTCNymph::MakeSummonedCreaturesImmuneToTrap(trap);
                    TrapCreated = true;
                }
            }
        }
    }
    CTCShotDefinitionBase::OnCollision(type, pos, normal, thing);
}
#pragma optimize("", on)
''')
