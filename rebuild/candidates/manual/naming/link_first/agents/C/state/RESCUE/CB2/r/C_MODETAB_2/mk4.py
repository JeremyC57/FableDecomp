exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/mk3.py').read())
M1=S+'/lanes/CB2/r/C_MODETAB_1/inc/engine/'
# Ice troll
c='CModeIceTrollGroundSmashIcicleAssault'
edit('NCreatureMode_%s.h'%c,[('#ifdef FABLE_RETAIL_ICICLE_ASSAULT_ALLOC_DECLS\n','#ifdef FABLE_RETAIL_ICICLE_ASSAULT_VTABLE\n'+OPT%('rows 0x00743BE0 and 0x008C7C00, which emit the class table 0x01268774','slots 2, 4, 5 and 11 and the two-argument constructor, names Ego_r.pdb + FableWin.pdb. Declarations only.')
  +ct(c,'008C7C00','CThing& thing, CThing& target')+v('008D6850',AU,2)+v('00743CA0',GA,4)+v('008D7630',OA,5)+v('00743CB0','bool IsRemoveOnDeactivate() const',11)+'#endif\n#ifdef FABLE_RETAIL_ICICLE_ASSAULT_ALLOC_DECLS\n')])
IT=''.join('#define FABLE_RETAIL_%s\n'%x for x in 'ICICLE_ASSAULT_PASS30 DEF_CLASS_BASE CTCBASE CCLASS CTHING C3DVECTOR CTCCREATUREMODEMANAGER CMAINGAMECOMPONENT CSNOWTROLLDEF ICICLE_ASSAULT_DEACTIVATE ICICLE_ASSAULT_ALLOC_DECLS ICICLE_ASSAULT_VTABLE'.split())
II='#include "fable_string.h"\n#include "engine/C3DVector.h"\n#include "engine/CThing.h"\n#include "engine/CTCCreatureModeManager.h"\n#include "engine/CIntelligentPointer.h"\n'
row('00743be0',c,FL+IP+IT,II+H(c),cbody(c,'',', Filter("ICICLE_ASSUALT")'),nt(c))
row('008c7c00',c,FL+IP+IT,II+H(c),cbody(c,'',', PTarget(&target), Filter("ICICLE_ASSUALT")',p='CThing& thing, CThing& target'),nt(c))
def wc(r):   # these rows see the container branch of the manager header
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); assert NC in t; open(f,'w',encoding='latin-1').write(t.replace(NC,''))
for r in ('00743be0','008c7c00'): wc(r)
# Guildmaster
ID='#define FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSHIELD_PASS22_IMPLICIT_DTOR\n'
edit('NCreatureMode_CModeGuildmasterPowerUpShield.h',[('    virtual ~CModeGuildmasterPowerUpSpeed();\n','#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSPEED_IMPLICIT_DTOR\n'
  +OPT%('row 0x00742E60, which emits the class table 0x01268624','slot 4 0x00742F10 (Ego_r.pdb + FableWin.pdb), and no user-declared destructor, as for the Shield class above. Same layout.')+v('00742F10',GA,4)+'#else\n    virtual ~CModeGuildmasterPowerUpSpeed();\n#endif\n')])
c='CModeGuildmasterPowerUpHeal'
edit('NCreatureMode_CModeGuildmasterPowerUpHeal.h',[('#include "engine/CModeStandBase.h"\nnamespace','#include "engine/CModeStandBase.h"\n#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS\n#include "engine/CAnimFilterOfGroup.h"\n#include "engine/CIntelligentPointer.h"\n#include "stlport/fable_containers.h"\nclass CThingAICreature;\n#endif\nnamespace'),
 ('    virtual void OnDeactivate();\n};\n}\n','    virtual void OnDeactivate();\n#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS\n'+OPT%('row 0x00742CE0, which emits the class table 0x012685BC','slot 4 and the members (Ego_r.pdb; the same four as CModeGuildmasterPowerUpShield). With it the class has retail\'s size.')
  +v('00742D90',GA,4)+'private:\n'+F68+mem('long Timer','+0x74')+'    std::vector<CIntelligentPointer<CThing> > LightningBeamParticleEmitters;   // +0x78\n    std::vector<CIntelligentPointer<CThingAICreature> > Guards;          // +0x84\n#endif\n};\n}\n#ifdef FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS\nFABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeGuildmasterPowerUpHeal) == 0x90);\n#endif\n')])
for r,c,h,sw in (('00742ce0','CModeGuildmasterPowerUpHeal','CModeGuildmasterPowerUpHeal','#define FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS\n'),('00742da0','CModeGuildmasterPowerUpShield','CModeGuildmasterPowerUpShield',ID),('00742e60','CModeGuildmasterPowerUpSpeed','CModeGuildmasterPowerUpShield',ID+'#define FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSPEED_IMPLICIT_DTOR\n')):
    row(r,c,'#define FABLE_RETAIL_CTCBASE\n'+FL+IP+sw,'#include "engine/ETCInterfaceType.h"\n'+H(h),cbody(c,'',', Filter("POWER_UP"), Timer(0)'),nt(h)); wc(r)
# SleepBed
c='CModeSleepBed'
open(IG+'NCreatureMode_CModeSleepBed.h','w').write('''#ifndef FABLE_ENGINE_NCREATUREMODE_CMODESLEEPBED_H
#define FABLE_ENGINE_NCREATUREMODE_CMODESLEEPBED_H
// NCreatureMode::CModeSleepBed (account C, %s): the whole class for the rows that emit its table 0x01275760. Base CTCCreatureModeManager::CModeBase (RTTI), members
// Ego_r.pdb, sizeof 0x34; names Ego_r.pdb + FableWin.pdb. The constructor is inline: 0x00848DB0 expands it, 0x0084B7C0 is its own copy. Needs FABLE_RETAIL_CMODEBASE_CTOR,
// FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CCOUNTEDPOINTER and FABLE_RETAIL_CANIMFILTEROFGROUP_CTOR; the table has 12 slots under FABLE_RETAIL_CMODEBASE_VIRTUALS.
#ifndef FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#endif
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CCountedPointer.h"
class CCreatureActionBase;
namespace NCreatureMode {
class CModeSleepBed : public CTCCreatureModeManager::CModeBase {
public:
    CModeSleepBed(CThing& thing, const CCharString& sleepAnimName, const CCharString& group)   // 0x0084B7C0
        : CTCCreatureModeManager::CModeBase(thing), Filter(group), SleepAnimName(sleepAnimName)
    {
    }
%s%s%s%s%sprivate:
%s%s%s};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeSleepBed) == 0x34);
#endif
'''%(D,mem('virtual ~CModeSleepBed()','0x0084B840'),v('0084B800',GT,1),v('008D6CB0',AU,2),v('008D6D40',FU,3),v('0084B810',GA,4),mem('CAnimFilterOfGroup Filter','+0x1c'),mem('CCharString SleepAnimName','+0x28'),mem('CCountedPointer<CCreatureActionBase> PRemoveAction','+0x2c')))
FC='#define FABLE_RETAIL_CANIMFILTEROFGROUP_CTOR\n'
def sub(r,subs,note):
    h,t,nl=head(r); n=len(h); ls=t.split('\n'); t='\n'.join(ls[:n]+['// '+note]+ls[n:])
    for a,b in subs:
        k=len(re.findall(a,t)); assert k==1,(r,a,k); t=re.sub(a,lambda m:b,t)
    open(N+'e/'+r+'.cpp','w',encoding='latin-1',newline='').write(t.replace('\n',nl))
sub('0084b7c0',[(r'#define FABLE_RETAIL_CMODEBASE_CTOR\n','#define FABLE_RETAIL_CMODEBASE_CTOR\n'+FC),(r'(?s)class CAnimFilterOfGroup \{ public:.*?\n\};\n\n#include "engine/CTCCreatureModeManager.h"\n',H(c)),(r'(?s)namespace NCreatureMode \{\n\nclass CModeSleepBed.*?\n\};\n\n\}\n\n','')],nt(c)%(tb(c),12))
sub('00848db0',[(r'#define FABLE_RETAIL_CMODEBASE_CTOR\n','#define FABLE_RETAIL_CMODEBASE_CTOR\n'+FC),(r'(?s)class CAnimFilterOfGroup \{ public:.*?\n\};\n#include "engine/CTCCreatureModeManager.h"\n',H(c)),(r'(?s)namespace NCreatureMode \{   // plan 3 kit S2_01.*?\n\};\n\}\n','')],nt(c)%(tb(c),12))
# Basic
sub('00742460',[(r'#define FABLE_RETAIL_CMODEBASE_CTOR\n','#define FABLE_RETAIL_CMODEBASE_CTOR\n#define FABLE_RETAIL_CMODEBASE_VIRTUALS\n')],'Table (account C, %s): the base\'s virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS, so the class table 0x012675BC has retail\'s 12 slots.'%D)
# sitting modes: TavernStool and the base's destructor
edit('NCreatureMode_CModeSitFloor.h',[('defined(FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_CTORS)\n#include','defined(FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_CTORS) || defined(FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL_CTOR)\n#include'),
  ('    virtual ~CModeSitTavernStool();\n    virtual unsigned long GetType() const;                               // 0x0094B5B0\nprivate:\n    unsigned char Filter[0xc];                                           // +0x2c CAnimFilterOfGroup\n',
   '#ifdef FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL_CTOR\n'+OPT%('row 0x0094B530, which emits the class table 0x01292FF8','slot 4, the typed Filter and no user-declared destructor, as for CModeSitBench above. Same layout.')+v('0094B5B0',GT,1)+v('0094B5C0',GA,4)+'private:\n'+mem('CAnimFilterOfGroup Filter','+0x2c')
   +'#else\n    virtual ~CModeSitTavernStool();\n    virtual unsigned long GetType() const;                               // 0x0094B5B0\nprivate:\n    unsigned char Filter[0xc];                                           // +0x2c CAnimFilterOfGroup\n#endif\n')],base=M1)
c='CModeSitTavernStool'
put('0094b530',c,NC+SIT+'#define FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL\n#define FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL_CTOR\n'+FL+H('CModeSitFloor')+'namespace NCreatureMode {\n%s::%s(CThing& thing)\n    : CModeSitBase(thing), Filter("SIT_TAVERN_STOOL")\n{\n}\n}\n'%(c,c),(NS%(tb(c),12)).replace(' (CModeSitBase)',''))
LT_='#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29\n#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR\n'
put('008d71d0','CModeSitBase',SIT+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CCOUNTEDPOINTER\n'+LT_+FL+'#include "engine/ETCInterfaceType.h"\n#include "fable_string.h"\n#include "engine/CAnimFilterOfGroup.h"\n'+H('CModeSitFloor')+'namespace NCreatureMode {\nCModeSitBase::~CModeSitBase()\n{\n}\n}\n',(NS%('01285698',12)).replace(' (CModeSitBase)',''))
# out-of-action modes
oab=oab.replace('virtual SLOT14 = 0;'.ljust(69),'virtual float GetModeDurationSeconds() const = 0;'.ljust(69)).replace('virtual SLOT15 = 0;'.ljust(69),'virtual void Recover() = 0;'.ljust(69)); assert 'SLOT' not in oab,oab
hdr('CModeOutOfActionBase',0x75,'// Table 0x0126743C, 16 slots; names Ego_r.pdb + FableWin.pdb. Slot 13 is the index that OnActivate 0x008D7270 hands to CTCDParticleEmitter::Create, slot 14 the time that it\n// multiplies with the frame rate, slot 15 what FrameUpdate 0x008D6620 calls at the end; in the PDBs the last three are private and const except Recover.\n'+NEED,oab,IPH)
c='CModeStunned'; HO=H('CModeOutOfActionBase')
def ooa(r,c,a,f): put(r,c,NC+FL+IP+HO+'namespace NCreatureMode {\nclass %s : public CModeOutOfActionBase {\npublic:\n'%c+ct(c,r.upper())+a+mem('CAnimFilterOfGroup Filter','+0x78')+'};\n%s::%s(CThing& thing)\n    : CModeOutOfActionBase(thing), Filter("%s")\n{\n}\n}\n'%(c,c,f),nt('CModeOutOfActionBase')%(tb(c),16))
ooa('00740160','CModeStunned',v('00740200',GT,1)+v('00740210',GA,4)+'private:\n'+v('008D9060',OD,6)+v('008D8FE0','void LeafInit()',12)+v('008D6670','long GetParticleEffectIndex() const',13)+v('008D6680','float GetModeDurationSeconds() const',14)+v('008DE650','void Recover()',15),'STUNNED')
ooa('00740250','CModeDazed',v('007402F0',GT,1)+v('00740300',GA,4)+'private:\n'+v('008D6650','long GetParticleEffectIndex() const',13)+v('008D6660','float GetModeDurationSeconds() const',14)+v('008DE620','void Recover()',15),'DAZED')
CTH=''.join('#define FABLE_RETAIL_%s\n'%x for x in 'CCLASS DEF_CLASS_BASE CTCBASE CTHING'.split())
put('008d7580','CModeOutOfActionBase',CTH+'#define FABLE_RETAIL_CCHARSTRING\n'+IP+'#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n'+HO+'namespace NCreatureMode {\nCModeOutOfActionBase::~CModeOutOfActionBase()\n{\n    if (PEmitter.Get() && !PEmitter.Get()->IsDead())\n        PEmitter.Get()->Kill(true);\n}\n}\n',nt('CModeOutOfActionBase')%('0126743c',16))
# deleting destructor on the constructor's file
h,t,nl=head('008c37c0'); src=[l for l in os.popen('cd %s/wt_cb2_h && git ls-files rebuild/src/compiled/00/8c'%S).read().split() if l.endswith('_008c3700.cpp')][0]
h=[l for l in h if not re.match(r'// (Model: local|LF5|   ?defined strongly|Plan phase 5|  The deleting destructor is emitted|  construction, nothing more)',l) and 'MakeOne' not in l and 'construction, nothing more' not in l and 'defined strongly' not in l]
open(N+'e/008c37c0.cpp','w',encoding='latin-1').write('\n'.join(h)+'\n// Unit (account C, %s): the file of the constructor 0x008C3700, whose object emits the class table and with it this function (no code of its own).\n#include "%s"\n'%(D,src.replace('rebuild/','../')))
