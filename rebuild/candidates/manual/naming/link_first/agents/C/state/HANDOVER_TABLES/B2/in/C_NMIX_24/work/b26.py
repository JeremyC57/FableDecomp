import re
B='SCRATCH/lanes/CD2/x24/src/'
rd=lambda r:open(B+r+'.cpp').read()
def wr(r,t): open(B+r+'.cpp','w').write(t)
def rep(r,*p):
    t=rd(r)
    for a,b in p:
        assert t.count(a)==1,(r,t.count(a),a[:90]); t=t.replace(a,b)
    wr(r,t)
def cut(r,a,b,new=''):   # from the start of a up to the start of b
    t=rd(r); i=t.index(a); j=t.index(b,i); wr(r,t[:i]+new+t[j:])
C='#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY\n'; E='#define FABLE_RETAIL_C3DANIMATIONSTATS_EVENTTIME\n'; IA='#include "engine/C3DAnimationInfo.h"\n'; IS='#include "engine/C3DAnimationStats.h"\n'
cut('006f9130','class C3DAnimationStats { public:','extern const float DELTA'); rep('006f9130',(C,C+E),(IA,IA+IS),('    if (stats->Duration >','    if (stats->GetDuration() >'),('= stats->Duration;','= stats->GetDuration();'),(' C3DAnimationStats is written here: in engine/C3DAnimationStats.h Duration is private without a getter and GetEventTime is not declared.',''))
cut('006f9790','class C3DAnimationStats { public:','float NAnimationEvents::'); rep('006f9790',(C,C+E),(IA,IA+IS),('time * stats->Duration','time * stats->GetDuration()'),(' C3DAnimationStats is written here: in engine/C3DAnimationStats.h Duration is private without a getter.',''))
cut('00a36df0','class C3DAnimationStats { public:','float C3DMeshObject::'); rep('00a36df0',(C,C+E+'#define FABLE_RETAIL_C3DMESHOBJECT_GETEVENTTIME\n'),(IA,IA+IS+'#include "engine/C3DMeshObject.h"\n'),(' C3DMeshObject and C3DAnimationStats are written here because their headers do not declare GetEventTime.',''))
cut('00773c00','class CTCShopKeeper { public:','inline bool IS_THING'); rep('00773c00',('#include "engine/CTCShop.h"\n','#include "engine/CTCShop.h"\n#include "engine/CTCShopKeeper.h"\n'),('#define FABLE_RETAIL_CTCSHOP_STOCKSTATE\n','#define FABLE_RETAIL_CTCSHOP_STOCKSTATE\n#define FABLE_RETAIL_CTCSHOPKEEPER_REPRESSOPINIONS\n'),('; CTCShopKeeper is written here because engine/CTCShopKeeper.h does not declare RepressOpinions.','.'))
cut('007b9f60','class CThingObject;\nclass CTCTavernBar','CIntelligentPointer<CThingObject> CTCTavernBar::'); rep('007b9f60',('#include "engine/CIntelligentPointer.h"\n','#include "engine/CIntelligentPointer.h"\n#include "engine/CTCTavernBar.h"\n\n'),('#define FABLE_RETAIL_CTCBASE\n','#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCTAVERNBAR_JUGS\n'),('; CTCTavernBar is written here because engine/CTCTavernBar.h does not declare GetJug.','.'))
cut('008fcf50','// The class is written here','void CAIStateGroupBase::','''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS
#include "engine/CAIStateGroupBase.h"

''')
cut('0088b910','class CAIBrain {','const CBrainUpdateZone* CAIBrain::'); rep('0088b910',('#define FABLE_RETAIL_FLIGHT_PASS29\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_FLIGHT_PASS29\n#define FABLE_RETAIL_CAIBRAIN_LIFETIME\n#define FABLE_RETAIL_CAIBRAIN_UPDATE\n'),('#include "engine/CBrainUpdateZone.h"\n','#include "engine/CDefPointer.h"\n#include "engine/CBrainUpdateZone.h"\nclass CBrainDef;\n#include "engine/CAIBrain.h"\n'),('// Classes: CBrainUpdateZone and the vector are the shared ones; CAIBrain is written here because engine/CAIBrain.h does not declare the function.','// Classes: the shared headers.'))
cut('0088b870','class CAIStateGroupBase { public:','CAIStateGroupBase* CAIBrain::'); rep('0088b870',('#include "engine/CAIBrain.h"\n','#include "engine/CAIBrain.h"\n#include "engine/CAIStateGroupBase.h"\n'),('#define FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL\n','#define FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL\n#define FABLE_RETAIL_CAISTATEGROUPBASE\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS\n#define FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS\n'),('// Classes: engine/CAIBrain.h; CAIStateGroupBase is written here because engine/CAIStateGroupBase.h does not declare IsRunnableMain.','// Classes: the shared headers.'))
