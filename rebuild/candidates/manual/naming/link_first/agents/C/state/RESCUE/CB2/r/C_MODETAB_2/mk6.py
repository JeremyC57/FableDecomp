exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/mk5.py').read())
ET=N+'et/'; os.makedirs(ET,exist_ok=True); G2=S+'/wt_cb2_g/'
def tst(r): return open(G2+[l for l in os.popen('cd %s && git ls-files rebuild/tests/00/%s'%(G2,r[2:4])).read().split() if l.endswith('_%s_test.cpp'%r)][0],encoding='latin-1',newline='').read()
def wt(r,t): open(ET+r+'.cpp','w',encoding='latin-1',newline='').write(t)
# 008d6620: the shared class
c='CModeOutOfActionBase'
shutil.copy([S+'/wt_cb2_g/'+l for l in os.popen('cd %s && git ls-files rebuild/src/compiled/00/8d'%G2).read().split() if l.endswith('_008d6620.cpp')][0],N+'head/008d6620.cpp')
keep('008d6620',c,CTH+'#define FABLE_RETAIL_CCHARSTRING\n'+IP+'#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n'+HO+'void NCreatureMode::CModeOutOfActionBase::FrameUpdate()\n{\n    CModeBase::FrameUpdate();\n    if (RecoveryCount > 0)\n        --RecoveryCount;\n    if (Recoverable && RecoveryCount == 0)\n        Recover();\n}\n',nn(c))
for r in ('008d6620','008d6650','008d6660','008d6670','008d6680'):
    t=tst(r)
    t=t.replace('long GetOutOfActionRecoveryFrames() { return 42; }','long GetStunnedParticleIndex() const { return 42; }').replace('ParentThing->GetOutOfActionRecoveryFrames()','ParentThing->GetStunnedParticleIndex()')
    t=t.replace('GetOutOfActionRecoveryFrames()','GetParticleEffectIndex()').replace('GetOutOfActionTimeSeconds()','GetModeDurationSeconds()')
    t=re.sub(r'(virtual \w+ Get(ParticleEffectIndex|ModeDurationSeconds)\(\))',r'\1 const',t); assert 'GetOutOf' not in t; wt(r,t)
wt('008d6a10',tst('008d6a10').replace('DragonRearUpBase_861d00','CModeStandBase_OnDeactivate').replace('SomeState* state','ParentThingModel* ParentThing').replace('SomeState* s ','ParentThingModel* s ').replace('this->state','this->ParentThing').replace('a.state','a.ParentThing').replace('b.state','b.ParentThing').replace('SomeState','ParentThingModel').replace('unsigned char flag; ','unsigned char ThingType; ').replace('.flag','.ThingType').replace('->flag','->ThingType').replace('Helper(','SuspendAI('))
wt('00662020','''#include <cstdio>
// Behaviour test for 0x00662020: CThingCreatureBase::GetStunnedParticleIndex() const reads the creature def's StunnedParticle (CThingCreatureDef +0xFC; Ego_r +0x104) through the def pointer at +0xE0.
struct Def { char pad[0xFC]; long StunnedParticle; };
struct Creature { char pad[0xE0]; Def* PDef; long GetStunnedParticleIndex() const { return PDef->StunnedParticle; } };
int main() {
 Def d; Creature c; c.PDef = &d;
 d.StunnedParticle = (long)0x89ABCDEF; if (c.GetStunnedParticleIndex() != (long)0x89ABCDEF) { std::printf("FAIL\\n"); return 1; }
 d.StunnedParticle = 0; if (c.GetStunnedParticleIndex() != 0) { std::printf("FAIL\\n"); return 2; }
 std::printf("00662020_TEST PASS\\n"); return 0;
}
''')
wt('008d6a30','''#include <cstdio>
// Behaviour test for 0x008D6A30: NCreatureMode::CModeDragonHover::OnActivate() runs the stand mode's OnActivate once, then CTCWillResponse::SetThingIsEpicSpellable(&ParentThing, false) once.
static int g_order = 0, g_base = 0, g_set = 0; static bool g_value = true; static void* g_thing = 0;
class CThing { public: int unused; };
class CTCWillResponse { public: static void SetThingIsEpicSpellable(CThing* thing, bool value) { g_set = ++g_order; g_thing = thing; g_value = value; } };
class CModeStandBase { public: CModeStandBase(CThing& thing) : ParentThing(thing) {} virtual ~CModeStandBase() {} virtual void OnActivate() { g_base = ++g_order; } protected: CThing& ParentThing; };
class CModeDragonHover : public CModeStandBase { public: CModeDragonHover(CThing& thing) : CModeStandBase(thing) {}
    virtual void OnActivate() { CModeStandBase::OnActivate(); CTCWillResponse::SetThingIsEpicSpellable(&ParentThing, false); } };
int main()
{
    CThing thing; CModeDragonHover mode(thing); mode.OnActivate();
    if (g_order != 2 || g_base != 1 || g_set != 2) { std::printf("BAD_CALL\\n"); return 1; }
    if (g_value) { std::printf("BAD_VALUE\\n"); return 1; }
    if (g_thing != &thing) { std::printf("BAD_THING\\n"); return 1; }
    std::printf("008d6a30_TEST PASS\\n"); return 0;
}
''')
# test tokens: is the PASS token of a changed test recorded anywhere?
hand=[('008d9740','?OnActivate@CModeJackOfBladesFloat@@QAEXXZ','?OnActivate@CModeJackOfBladesFloat@NCreatureMode@@UAEXXZ'),('008d77a0','?FrameUpdate@CModeJackOfBladesScream@@QAEXXZ','?FrameUpdate@CModeJackOfBladesScream@NCreatureMode@@UAEXXZ'),
('008d6a10','?OnDeactivate@CModeDragonRearUp@@QAEXXZ','?OnDeactivate@CModeDragonRearUp@NCreatureMode@@UAEXXZ'),('008d6a30','@FableDestValV_008d6a30@4','?OnActivate@CModeDragonHover@NCreatureMode@@UAEXXZ'),
('008e7a00','?OnActivate@CModeBriarRoseTeleportInvulnerable@NCreatureMode@@QAEXXZ','?OnActivate@CModeBriarRoseTeleportInvulnerable@NCreatureMode@@UAEXXZ'),
('00662020','?Getter_FieldE0_FC@@YIIPBUGetter_FieldE0_FC_OuterOverlay@@@Z','?GetStunnedParticleIndex@CThingCreatureBase@@QBEJXZ')]+[(a,'?%s@CMode%s@NCreatureMode@@UAE%sXZ'%(o,c,t),'?%s@CMode%s@NCreatureMode@@EBE%sXZ'%(n,c,t)) for a,c,o,n,t in (('008d6650','Dazed','GetOutOfActionRecoveryFrames','GetParticleEffectIndex','J'),('008d6660','Dazed','GetOutOfActionTimeSeconds','GetModeDurationSeconds','M'),('008d6670','Stunned','GetOutOfActionRecoveryFrames','GetParticleEffectIndex','J'),('008d6680','Stunned','GetOutOfActionTimeSeconds','GetModeDurationSeconds','M'))]
open(N+'HAND0.tsv','w').write('x\n'+''.join('%s\t%s\t%s\t%s\n'%(a,o,n,a) for a,o,n in hand)); open(N+'new_names.tsv','w').write(''.join('%s\t%s\n'%(a,n) for a,o,n in hand))
