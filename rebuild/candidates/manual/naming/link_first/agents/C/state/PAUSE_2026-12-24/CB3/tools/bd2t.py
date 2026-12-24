# bd2t.py: C_BASEDTOR_1, the twelve deleting destructors as the compiler's own function of the real class. thin = through the row whose code stores the class table; 006953c0 / 006e1ad0 = from the shared header of the class
import os,sys,re,subprocess; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
AD.update({'??1CBaseClass@@UAE@XZ':0x99a2e0,'??3@YAXPAX@Z':0xbfe9bc})
# row: parent row, own name, class for the text, class table, basis of the name
T={'004c7000':('004c6fb0','CMessageBase@NTCMessages','012398f8','both PDBs'),'004cb780':('004cb750','CMessageClearPrimitives@NTCMessages','01239a8c','both PDBs'),'005d9f50':('005d8c90','CMessageOnPickup@NTCMessages','012554e0','both PDBs'),
'007a6be0':('007a6650','CMessageOnMeshReplaced@NTCMessages','0126cb54','both PDBs'),'006954d0':('00695480','CActionEventCameraShake@NCreatureAction','0125c0fc',''),'00695540':('006954f0','CActionEventSound@NCreatureAction','',''),'006955b0':('00695560','CActionEventShot@NCreatureAction','',''),
'00aab9a0':('00aab980','CASoundEmitter','0129e684',''),'00aacf70':('00aacf40','CASoundReceiver','0129e754',''),'00aad0d0':('00aad020','CSoundReceiverLH','0129e76c',''),'006953c0':(None,'CActionEventBase@NCreatureAction','0125c0c0',''),'006e1ad0':(None,'?$CParticleUpdateParamDesc@KK@NParticleEngine','0125fee4','')}
own=lambda a:'??_G'+T[a][1]+'@@UAEPAXI@Z'
H={'006953c0':'''#include "engine/NCreatureActionEvents.h"

// Fidelity: scaffolding, not retail: the class is abstract, so a derived object is made; its constructor stores the base's class table and VC7.1 emits this function beside it.
NCreatureAction::CActionEventBase* MakeOne()
{
    return new NCreatureAction::CActionEventSound;
}
''','006e1ad0':'''#define FABLE_RETAIL_ORBIT_UPDATE_PARAMS_PASS30          // the descriptor has no destructor of its own
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMDESC_CTOR
#include "engine/CPSCBase.h"

// Fidelity: scaffolding, not retail: an object of the class is made, so that VC7.1 emits its class table and this function beside it.
NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>* MakeOne()
{
    return new NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>;
}
'''}
if __name__=='__main__':
    for a in ('006953c0','006e1ad0'):
        q=f'{L}/nv/{a}.t.cpp'; o=q[:-3]+'obj'; open(q,'w').write(H[a]); r=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',q,o]+(ent[a].get('CompilerFlags') or '').split(),capture_output=True,text=True)
        if r.returncode: print(a,r.stdout[-900:],r.stderr[-300:]); continue
        n=g(o); print(a,own(a) in n and exe(n[own(a)],int(a,16)),[(k,len(v[0]),[x for _,x,_ in v[1]]) for k,v in n.items()])
