import sys; sys.path.insert(0,'.')
from hd import new
S='w/06'
t=open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/7fdb_ok.cpp',encoding='latin1').read()
defs=[l for l in t.split('\n') if l.startswith('#define')]
hd9=[l for l in t.split('\n') if l.startswith('// ') and not l.startswith('// Leaf')]
FIL='''namespace {
class CThingFilter_IsAffectedByObstructions {               // operator() 0x007FDA20%s
public:
    bool operator()(const CThing& thing) const
    {
        const CTCCreatureModeManager* mode_manager;
        if (thing.PeekTC(&mode_manager) && mode_manager->GetCurrentMode().GetType() == NCreatureMode::MODE_HIT_BY_EPIC_SPELL)
            return false;
        return true;
    }
};
}
'''%', expanded in the search 0x007FDB10'
inc='''#include <stddef.h>
#include "engine/C3DVector.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_IsWithinArea.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
'''
top='\n'.join(l for l in t.split('\n') if l.startswith('//'))+'\n'
opt=dict(a.split('=') for a in sys.argv[1:])
drop=[x for x in opt.get('drop','').split(',') if x]
D=[d for d in defs if d.split()[1] not in ['FABLE_RETAIL_CTCCREATUREMODEMANAGER','FABLE_RETAIL_CTHING_GETTC_EXPANDED']+drop]
new(S,'007fdb10',top+'\n'.join(D)+'\n'+inc+FIL+t[t.index('template void CThingSearchTools'):])
R=__import__('glob').glob('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_ed2/rebuild/src/compiled/00/7f/*007fd580.cpp')[0]
h=open(R,encoding='latin1').read(); C=h[:h.index('// Shape:')]
C=C.replace('(manifest label carries another instantiation)','').replace('// @ 0x007FDB10 ,','// @ 0x007FDB10,')
C+='''// Shape: the search and std::_For_each are the templates of the shared header and of this unit, as in retail, so the compiler knows that neither lets
//   the vector's address escape and keeps its first pointer in esi. No stand-in body and no inline control.
'''
E_=['FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33']
D2=D+['#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE','#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_POINTER_LIST_CTOR','#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_FRAMEUPDATE','#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_IGNORE_VECTOR']
b=h[h.index('class CKeepOutOffSmearedOutLine'):h.index('class CTCBase\n')]
body='''void CTCDPhysicalObstruction::UpdateAdditionalImpulse()
{
    std::vector<CThingCreatureBase*> creatures;
    CThingFilter_IsWithinArea withinArea(StartPos, EndPos, Radius, false);
    C2DBoxI area = NPhysicsHelpers::GetLineThingSearchArea(StartPos, EndPos, Radius);
    GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area,
        CFilter_Bind3<CThingFilter_IsNotList, CThingFilter_IsWithinArea, CThingFilter_IsAffectedByObstructions>(
            CThingFilter_IsNotList(ThingsToIgnoreObstruction), withinArea, CThingFilter_IsAffectedByObstructions()), creatures);
    std::_For_each(creatures.begin(), creatures.end(), CKeepOutOffSmearedOutLine(StartPos, EndPos, Radius));
}
'''
new(S,'007fd580',C+'\n'.join(D2)+'\n'+inc+'#include "engine/CTCDPhysicalObstruction.h"\nnamespace NPhysicsHelpers { C2DBoxI __fastcall GetLineThingSearchArea(const C3DVector& start, const C3DVector& end, float radius); }   // 0x008F58C0\n'+FIL+b+body)
