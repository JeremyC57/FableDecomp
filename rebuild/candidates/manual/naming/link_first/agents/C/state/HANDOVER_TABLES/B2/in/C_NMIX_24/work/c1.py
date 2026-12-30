"""c1.py: the edits of the cure (29 December 12:2x) in src"""
B='SCRATCH/lanes/CD2/x24/src/'
def ed(r,*p):
    t=open(B+r+'.cpp').read()
    for a,b in p:
        assert t.count(a)==1,(r,t.count(a),a[:90]); t=t.replace(a,b)
    open(B+r+'.cpp','w').write(t)
def cut(r,a,b,x):
    t=open(B+r+'.cpp').read(); i=t.index(a); j=t.index(b,i); open(B+r+'.cpp','w').write(t[:i]+x+t[j:])
# 0065f056
ed('0065f056',('// Classes: the shared headers; CNearestBuildingWithProperty has none.\n','// Classes: the shared headers.\n'),('#include "engine/CThingBuilding.h"\n','#include "engine/CThingBuilding.h"\n#include "engine/CNearestBuildingWithProperty.h"\n'))
cut('0065f056','class CNearestBuildingWithProperty { public:','\nvoid CNearest','')
# 006f9640
ed('006f9640',('// Classes: the shared headers; CIsEventIndexEqualTo (Ego_r.pdb) has none.\n','// Classes: the shared headers.\n'),('#include "engine/NAnimationEvents_CManager.h"\n','#include "engine/NAnimationEvents_CManager.h"\n#include "engine/NAnimationEvents_CIsEventIndexEqualTo.h"\n'))
cut('006f9640','namespace NAnimationEvents {\nclass CIsEvent','\nbool NAnim','')
# 007f50b0
ed('007f50b0',('// Classes: the shared headers; CTCSoundAtmosphere and CTCSoundAtmosphereVillage have none.\n','// Classes: the shared headers.\n'),('#include "engine/CThingBuilding.h"\n','#include "engine/CThingBuilding.h"\n#include "engine/CTCSoundAtmosphere.h"\n'))
cut('007f50b0','class CSoundAtmospheresDef;\n','\nvoid CTCSound','')
# 008f4b00
ed('008f4b00',('// Classes: the shared headers; CCreatureAction_DragonFlyInto has none.\n','// Classes: the shared headers.\n'),('#include "engine/CAnimSet.h"\n','#include "engine/CAnimSet.h"\n#include "engine/CCreatureAction_DragonFlyInto.h"\n'))
cut('008f4b00','class CCreatureAction_DragonFlyInto : public','\nvoid CCreature','')
# 00946b50
ed('00946b50',('// Classes: the shared headers; the state group is written here: it calls 0x00946730 in the form that this row has, (CThing*), and the PDBs have (const CThing&) const, so engine/CAIStateGroup_LightHomeCandle.h can not declare it.\n','// Classes: the shared headers.\n'),
 ('#include "fable_compiler.h"\n','#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_VIRTUAL_MODEL\n#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE\n#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_CANDLECALLS\n#include "fable_compiler.h"\n'),
 ('#include "engine/CAIBrain.h"\n','#include "engine/CAIBrain.h"\n#include "engine/CAIStateGroup_LightHomeCandle.h"\n'),('IsCandleInNeedOfChanging(PCandle.Get())','IsCandleInNeedOfChanging(*PCandle)'))
cut('00946b50','class CAIStateGroup_LightHomeCandle : public','inline bool IS_','')
ed('00ae81f0',('CArray<C3DVertexBlend2> copy ctor 0x00AE5D80','vector<C3DVertexBlend2> copy ctor 0x00AE5D80'))
