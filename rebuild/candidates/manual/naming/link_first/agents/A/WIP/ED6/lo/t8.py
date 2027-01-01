"""t7.py : trial texts w/lt7: the rows that were still open"""
import os,re
s_=open(os.environ['S']+'/keep/ED6/lo/t2.py').read(); exec(s_[:s_.index("put('00406880'")].replace('w/lt2/','w/lt8/'))
def leaf(a): return re.search(r'^// Leaf: .*$',rt(a),re.M).group(0)+'\n'
base=lambda a: os.path.basename(src(a))
put('005bb4e6','''// Leaf: ?_M_insert_overflow@?$vector@W4EClothingSuitPart@@V?$allocator@W4EClothingSuitPart@@@std@@@std@@IAEXPAW4EClothingSuitPart@@ABW43@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_SUIT_PART_FILL_N_SIZE_BODY
#include "engine/EClothingSuitPart.h"
template void std::vector<EClothingSuitPart, std::allocator<EClothingSuitPart> >::_M_insert_overflow(EClothingSuitPart*, const EClothingSuitPart&, const std::__false_type&, unsigned int, bool);
''')
t=rt('0089a6e0'); s=rt('0089a510'); h=s[s.index('#include "fable_compiler.h"'):s.index('CScriptThing CGameScriptInterface::')]; b=t[t.index('CScriptThing CGameScriptInterface::'):].replace('CScriptThingVector things;','std::vector<CScriptThing> things;')
put('0089a6e0',leaf('0089a510').replace('GetNearestWithScriptName','GetFurthestWithScriptName')+h+b)
H='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CDEFINITIONMANAGER\n#define FABLE_RETAIL_CRESOURCELIST\n#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS\n#define FABLE_RETAIL_CHITPARAMETERS_DAMAGEMAP\n#define FABLE_RETAIL_CHITPARAMETERS_AUGMENTATIONS\n#define FABLE_RETAIL_CHITPARAMETERS_CTOR\n#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE\n#include "fable_compiler.h"\n#include <stddef.h>\n#include "fable_string.h"\n#include "engine/CDefClassBase.h"\n#include "engine/CDefPointer.h"\n#include "engine/CMaterialDef.h"\n#include "engine/C3DVector.h"\n#include "engine/CThing.h"\n#include "engine/CIntelligentPointer.h"\n#include "engine/CHitParameters.h"\n'
put('007a3bc0',leaf('007a3bc0')+H+rt('007a3bc0')[rt('007a3bc0').index('CHitParameters::CHitParameters()\n'):])
p='\n'.join(l for l in rt('007fbe50').split('\n') if re.match(r'#(define|include)|class \w+;$',l))+'\n'
put('007fba20',(leaf('007fba20') if 'Leaf:' in rt('007fba20') else '// Leaf: ?AddStrikeExplosion@CTCKraken@@QAEXPAVCThing@@@Z\n')+p+'''void CTCKraken::AddStrikeExplosion(CThing* explosion)
{
    ExplosionList.push_back(CIntelligentPointer<CThing>(explosion));
    CTCDExplosion* ptcd_explosion;
    explosion->GetTCDriver(&ptcd_explosion);
    ptcd_explosion->SetThingAsImmune(*ParentThing);
    for (std::list<CIntelligentPointer<CThing> >::iterator it = Tentacles.begin(); it != Tentacles.end(); ++it) {
        if ((*it).Get() && !(*it)->IsDead())
            ptcd_explosion->SetThingAsImmune(*(*it).Get());
    }
}
''')
open(D+'rows','w').write('\n'.join(R)+'\n')
