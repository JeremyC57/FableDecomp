"""t7.py : trial texts w/lt7: the rows that were still open"""
import os,re
s_=open(os.environ['S']+'/keep/ED6/lo/t2.py').read(); exec(s_[:s_.index("put('00406880'")].replace('w/lt2/','w/lt7/'))
def leaf(a): return re.search(r'^// Leaf: .*$',rt(a),re.M).group(0)+'\n'
base=lambda a: os.path.basename(src(a))
put('00b83d20',leaf('00b83d20')+'#include "../src/compiled/00/b8/%s"\n'%base('00b81cf0'))
put('00f39d10','// Leaf: ??_GCSurfaceCompositor@@UAEPAXI@Z\n#include "../src/compiled/00/f3/%s"\n'%base('00f38990'))
put('0041cfb2',leaf('0041cfb2')+'#include "../src/compiled/00/41/%s"\n'%base('0041db84'))
put('00f25ca0',leaf('00f25ca0')+'''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CArenaWaveDef.h"
unsigned long CArenaWaveDef::GetSizeofClass()
{
    return sizeof(CArenaWaveDef);
}
''')
put('00a8d8c0','''// Leaf: ??$__copy@PAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

class CScopedMemoryHandle;
namespace std {
typedef CCountedPointer<CScopedMemoryHandle> MemoryHandlePointer;
template MemoryHandlePointer* __fastcall __copy(MemoryHandlePointer*, MemoryHandlePointer*, MemoryHandlePointer*, const random_access_iterator_tag&, int*);
}
''')
put('00ad9f10',rep(rt('00ad9f10'),('#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33\n','')))
put('005bb4e6','''// Leaf: ?_M_insert_overflow@?$vector@W4EClothingSuitPart@@V?$allocator@W4EClothingSuitPart@@@std@@@std@@IAEXPAW4EClothingSuitPart@@ABW43@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_SUIT_PART_FILL_N_SIZE_BODY
#include "engine/EClothingSuitPart.h"
template void std::vector<EClothingSuitPart, std::allocator<EClothingSuitPart> >::_M_insert_overflow(EClothingSuitPart*, const EClothingSuitPart&, const std::__false_type&, unsigned int, bool);
''')
t=rt('0089a6e0'); i=t.index('class CCPPointerInfo'); j=t.index('class CCharString'); t=t[:i]+'#include "engine/CCountedPointer.h"\n'+t[j:]
t=t.replace('CCountedScriptImp PImp;','CCountedPointer<CScriptThing> PImp;')
i=t.index('struct CScriptThingVector {'); j=t.index('class CGameScriptInterface { public:'); s=rt('0089a510'); k=s.index('namespace std {\ntemplate <class T> class allocator;'); l=s.index('using std::vector;')
t=t[:i]+s[k:l]+t[j:]; t=t.replace('CScriptThingVector things;','std::vector<CScriptThing> things;'); i=t.index('class CGameScriptInterface { public:'); j=t.index('CScriptThing CGameScriptInterface::'); t=t[:i]+'#define FABLE_RETAIL_NSCRIPT\n#include "engine/CGameScriptInterface.h"\n\n'+t[j:]
put('0089a6e0',t)
H=''.join('#define %s\n'%x for x in 'FABLE_RETAIL_CHITPARAMETERS_CTOR FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS FABLE_RETAIL_CHITPARAMETERS_DAMAGEMAP FABLE_RETAIL_CHITPARAMETERS_AUGMENTATIONS FABLE_RETAIL_STLP_MAP FABLE_RETAIL_STLP_VECTOR FABLE_RETAIL_CINTELLIGENTPOINTER FABLE_RETAIL_DEF_CLASS_BASE'.split())
put('007a3bc0',leaf('007a3bc0')+H+'''#include "fable_string.h"
#include "engine/CHitParameters.h"
'''+rt('007a3bc0')[rt('007a3bc0').index('CHitParameters::CHitParameters()\n'):])
p='\n'.join(l for l in rt('007fbe50').split('\n') if re.match(r'#(define|include)|class \w+;$',l))+'\n'
put('007fba20',(leaf('007fba20') if 'Leaf:' in rt('007fba20') else '// Leaf: ?AddStrikeExplosion@CTCKraken@@QAEXPAVCThing@@@Z\n')+p+'''void CTCKraken::AddStrikeExplosion(CThing* explosion)
{
    ExplosionList.push_back(CIntelligentPointer<CThing>(explosion));
    CTCDExplosion* ptcd_explosion;
    explosion->GetTCDriver(&ptcd_explosion);
    ptcd_explosion->SetThingAsImmune(*PThing);
    for (std::list<CIntelligentPointer<CThing> >::iterator it = Tentacles.begin(); it != Tentacles.end(); ++it) {
        if ((*it).Get() && !(*it)->IsDead())
            ptcd_explosion->SetThingAsImmune(*(*it).Get());
    }
}
''')
open(D+'rows','w').write('\n'.join(R)+'\n')
