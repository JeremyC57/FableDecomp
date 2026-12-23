import glob,sys
R='LANEROOT/p9_b6/'; W=R+'wt3/rebuild/src/compiled/00/'
import subprocess
rd=lambda a:subprocess.run(['git','-C',R+'wt3','show','HEAD:'+glob.glob(W+f'{a[2:4]}/*_{a}.cpp')[0][len(R+'wt3/'):]],capture_output=True,text=True).stdout.replace('\r','')
D=lambda t:[l.split()[1] for l in t.split('\n') if l.startswith('#define')]
h=rd('00768210'); n=h[:h.index('#include "fable_compiler.h"')]
a=D(rd('007677e0')); b=D(rd('0071de20'))
drop=set(sys.argv[1].split(',')) if len(sys.argv)>1 else set(); add=sys.argv[2].split(',') if len(sys.argv)>2 and sys.argv[2] else []
b=[x for x in b if 'STLP' in x or 'QUICK_MENU' in x]
d=[]
for x in a+b+add:
    if x not in d and x not in drop: d.append(x)
t=n+''.join(f'#define {x}\n' for x in d)+'''#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CTCHeroMorph_SerialiseOwners.h"

// Retail calls these three range destructions and expands the one over ParticleAndEndPoints inside them: explicit instances of the shared body, as the
// shared CTCObjectAugmentations.h does it for ~vector<ParticleAndEndPoints>.
#ifdef _MSC_VER
template __declspec(noinline) void FABLE_FASTCALL std::__destroy_aux<std::vector<ParticleAndEndPoints>*>(std::vector<ParticleAndEndPoints>*, std::vector<ParticleAndEndPoints>*, const std::__false_type&);
template __declspec(noinline) void FABLE_FASTCALL std::__destroy_aux<std::vector<AttackParticleAndEndPoints>*>(std::vector<AttackParticleAndEndPoints>*, std::vector<AttackParticleAndEndPoints>*, const std::__false_type&);
#endif

void CTCObjectAugmentations::CopyAugmentationDataFromThing(const CThing& thing)
{
    const CTCObjectAugmentations* other;
    if (thing.PeekTC(TCI_OBJECT_AUGMENTATIONS, &other)) {
        ParticleEffects.clear();
        AttackParticleEffects.clear();
        Augmentations.clear();
        Augmentations.reserve(other->Augmentations.size());
        std::copy(other->Augmentations.begin(), other->Augmentations.end(), std::back_inserter(Augmentations));
        AttachAugmentationParticles();
        SetupAugmentationSounds();
    }
}
'''
open(R+'B_COPYTATTOO_1/t.cpp','w').write(t)
