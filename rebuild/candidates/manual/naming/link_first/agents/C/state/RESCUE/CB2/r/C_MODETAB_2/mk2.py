# C_MODETAB_2 batch 2: classes with several rows, headers with switches (run after mk.py)
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/mk.py').read())
C='// '
def hdr(cls,size,evid,body,inc='',also='',post='',pack=False,pre=''):
    g='FABLE_ENGINE_NCREATUREMODE_'+cls.upper()+'_H'
    t='''#ifndef %s
#define %s
// NCreatureMode::%s (account C, %s): the whole class for the rows that define its functions or emit its table.
%s// Layout: Ego_r.pdb members, sizeof 0x%x in retail. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's.
%s%s#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
%snamespace NCreatureMode {
%s%s%s%s}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::%s) == 0x%x);
#endif
'''%(g,g,cls,D,evid,size,''.join('#ifndef %s\n%s\n#endif\n'%(x.split()[1],x) for x in SB.strip().split('\n')),inc and '' or '',inc,pre,'#pragma pack(push, 1)\n' if pack else '',body,'#pragma pack(pop)\n' if pack else '',cls,size)
    open(N+'inc/engine/NCreatureMode_'+cls+'.h','w').write(t)
IPH='#include "engine/CIntelligentPointer.h"\n'
F68=mem('CAnimFilterOfGroup Filter','+0x68')
NEED='// Needs FABLE_RETAIL_CINTELLIGENTPOINTER.\n'
hdr('CModeJackOfBladesScream',0xbc,'// Table 0x01267D5C; names Ego_r.pdb + FableWin.pdb.\n'+NEED,'class CModeJackOfBladesScream : public CModeStandBase {\npublic:\n'+ct('CModeJackOfBladesScream','00740450')+v('00740500',GT,1)+v('008D77A0',FU,3)+v('00740510',GA,4)+v('008D9870',OA,5)+v('008D78E0',OD,6)
  +mem('void SetSwordObject(CThing& sword)','0x008D7370')+'private:\n'+F68+mem('CIntelligentPointer<CThing> PSword','+0x74')+mem('CRightHandedSet InitialSwordRHS','+0x7c')+mem('bool SwordFalling','+0x94')+mem('long SwordFallTimer','+0x98')+mem('CIntelligentPointer<CThing> PEmitter','+0x9c')+mem('C3DVector SwordFallPos','+0xa4')+mem('C3DVector InitialSwordPos','+0xb0')+'};\n',IPH+'#include "engine/C3DVector.h"\n#include "engine/CRightHandedSet.h"\n')
hdr('CModeDragonGetHit',0x80,'// Table 0x012683E4; names Ego_r.pdb + FableWin.pdb.\n'+NEED,'class CModeDragonGetHit : public CModeStandBase {\npublic:\n'+ct('CModeDragonGetHit','007419B0')+v('00741A40',GT,1)+v('008E06E0',FU,3)+v('00741A50',GA,4)+v('008D7510',OA,5)+v('008D69D0',OD,6)
  +'private:\n'+F68+mem('CIntelligentPointer<CThing> PTarget','+0x74')+mem('long Timer','+0x7c')+'};\n',IPH)
hdr('CModeDragonRearUp',0x78,'// Table 0x01268420; names Ego_r.pdb + FableWin.pdb.\n','class CModeDragonRearUp : public CModeStandBase {\npublic:\n'+ct('CModeDragonRearUp','00741A90')+ct('CModeDragonRearUp','008D84F0','CThing& thing, float seconds')+v('00741B10',GT,1)+v('008E0730',FU,3)+v('00741B20',GA,4)+v('008D69F0',OA,5)+v('008D6A10',OD,6)
  +'private:\n'+F68+mem('long Timer','+0x74')+'};\n')
hdr('CModeScorpionKingTailPlunge',0xbc,'// Table 0x01285860; names Ego_r.pdb + FableWin.pdb. TargetPos, TailPos and the pointers behind bRecovering are byte-packed, as in the PDB (TargetPos 137).\n'+NEED,'class CModeScorpionKingTailPlunge : public CModeStandBase {\npublic:\n'+ct('CModeScorpionKingTailPlunge','008D81F0')+v('008E3780',GT,1)+v('008E0D20',FU,3)+v('008E3790',GA,4)+v('008D9E30',OA,5)+v('008D7930',OD,6)
  +mem('void SetTarget(CThingCreatureBase& target)','0x008D7430')+'private:\n'+mem('long RecoveryCount','+0x68')+mem('long DustEffectCounter','+0x6c')+mem('long SpikeTime','+0x70')+mem('long SpikeDecisionTime','+0x74')+mem('CAnimFilterOfGroup Filter','+0x78')+mem('CThingCreatureBase* PCreature','+0x84')+mem('bool bRecovering','+0x88')+mem('C3DVector TargetPos','+0x89')+mem('C3DVector TailPos','+0x95')
  +mem('CIntelligentPointer<CThingCreatureBase> PTarget','+0xa1')+mem('CIntelligentPointer<CThing> PTailEmitter','+0xa9')+mem('CIntelligentPointer<CThing> PDustTrailEmitter','+0xb1')+'};\n',IPH+'#include "engine/C3DVector.h"\nclass CThingCreatureBase;\n',pack=True)
oab=('#pragma pack(push, 1)\nclass CModeOutOfActionBase : public CModeStandBase {                  // table 0x0126743C, 16 slots\npublic:\n'
  '    CModeOutOfActionBase(CThing& thing) : CModeStandBase(thing), RecoveryCount(0), Recoverable(true) {}   // expanded in 0x00740160 and 0x00740250\n'
  +mem('virtual ~CModeOutOfActionBase()','0x008D7580')+v('008D6620',FU,3)+v('008D7270',OA,5)+v('008D8F30',OD,6)+'protected:\n'+mem('long RecoveryCount','+0x68')+mem('bool Recoverable','+0x6c')+mem('CIntelligentPointer<CThing> PEmitter','+0x6d')
  +'private:\n'+v('0073DA10','void LeafInit()',12)+v('0073DA20','long GetParticleEffectIndex() const',13)+mem('virtual SLOT14 = 0','slot 14')+mem('virtual SLOT15 = 0','slot 15')+'};\n#pragma pack(pop)\n')
open(N+'oab.txt','w').write(oab)
# rows on headers
def row(r,cls,defs,inc,body,note=None,tab=None,n=12):
    put(r,cls,NC+SB+defs+inc+'namespace NCreatureMode {\n'+body+'}\n',(note or NOTE)%(tab or tb(cls),n))
def cbody(c,text,init='',b='',p='CThing& thing',pre=''): return pre+'%s::%s(%s)\n    : CModeStandBase(thing)%s\n{\n%s}\n'%(c,c,p,init,b)
def H(c): return '#include "engine/NCreatureMode_%s.h"\n'%c
def noSB(r):
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); assert SB in t; open(f,'w',encoding='latin-1').write(t.replace(SB,''))
def nt(c): return 'Class (account C, %s): the shared engine/NCreatureMode_%s.h in place of the local copies; the class table 0x%%s has retail\'s %%d slots.'%(D,c)
c='CModeJackOfBladesFloat'; row('00740340',c,FL+IP+'#define FABLE_RETAIL_MODE_JACK_OF_BLADES_FLOAT_PASS33\n',H(c),cbody(c,'',', Filter("JACK_OF_BLADES_FLOAT")'),nt(c))
c='CModeJackOfBladesScream'; row('00740450',c,FL+IP+'#define FABLE_RETAIL_CRIGHTHANDEDSET\n#define FABLE_RETAIL_CRIGHTHANDEDSET_SET\n',H(c),cbody(c,'',', Filter("JACK_OF_BLADES_SCREAM"), SwordFalling(false), SwordFallTimer(0)'),nt(c)); noSB('00740450')
c='CModeDragonLanded'; row('007418d0',c,FL+IP+'#define FABLE_RETAIL_MODE_DRAGON_LANDED_PASS33\n',H(c),cbody(c,'',', Filter("LANDED"), UseHeadTurning(true)'),nt(c))
c='CModeDragonGetHit'; row('007419b0',c,FL+IP,H(c),cbody(c,'',', Filter("GET_HIT"), Timer(0)'),nt(c)); noSB('007419b0')
c='CModeDragonRearUp'; row('00741a90',c,FL,H(c),cbody(c,'',', Filter("REAR_UP"), Timer(0)'),nt(c)); noSB('00741a90')
MG='#include "engine/CMainGameComponent.h"\n'
row('008d84f0',c,FL,H(c)+MG,cbody(c,'',', Filter("REAR_UP"), Timer((long)(CMainGameComponent::GetConstantFPS() * seconds))',p='CThing& thing, float seconds'),nt(c)); noSB('008d84f0')
c='CModeDragonHover'; HV='#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27\n#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_VIRTUALS\n'
row('00741b60',c,FL+IP+HV,H(c),cbody(c,'',', Filter("HOVER"), UseHeadTurning(true)'),nt(c))
row('008d8580',c,FL+IP+HV,H(c),cbody(c,'',', Filter("HOVER"), PTarget(&target), UseHeadTurning(true)',p='CThing& thing, CThing& target'),nt(c))
