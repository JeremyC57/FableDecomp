import re
B='SCRATCH/lanes/CD2/x24/src/'
def rd(r): return open(B+r+'.cpp',encoding='latin-1',newline='').read().replace('\r\n','\n')
def wr(r,t): open(B+r+'.cpp','w',encoding='latin-1',newline='').write(t.rstrip('\n')+'\n')
IP='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n%s#include "engine/CIntelligentPointer.h"\nclass CThingObject;\n'
for r,sig,leaf,sw in(('0065d795','const CIntelligentPointer<CThingObject>&','??0?$CIntelligentPointer@VCThingObject@@@@QAE@ABV0@@Z','#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY\n#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE\n'),('0065e133','CThingObject*','??0?$CIntelligentPointer@VCThingObject@@@@QAE@PAVCThingObject@@@Z','#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE\n'),('00717f90','','??0?$CIntelligentPointer@VCThingObject@@@@QAE@XZ','')):
    t=rd(r); head=t[:re.search(r'^#include',t,re.M).start()]; head=re.sub(r'^// Leaf:.*$','// Leaf: '+leaf,head,flags=re.M)
    prag='#pragma optimize("s", on)   // size-optimised TU: push dword ptr [esp+8]\n' if r=='0065e133' else ''
    wr(r,head+IP%sw+prag+'template CIntelligentPointer<CThingObject>::CIntelligentPointer(%s);'%sig)
t=rd('0065f317'); wr('0065f317','''// protected: std::_List_node<CIntelligentPointer<CThingBuilding>>* std::list<CIntelligentPointer<CThingBuilding>>::_M_create_node(const CIntelligentPointer<CThingBuilding>&) -- STLport 4.6 _list.h: allocate a node (16 bytes) and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@IAEPAU?$_List_node@V?$CIntelligentPointer@VCThingBuilding@@@@@2@ABV?$CIntelligentPointer@VCThingBuilding@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F317, 33 bytes. Callees: malloc 0x00BFEA0E, CIntelligentPointer<CThingBuilding>'s copy constructor 0x0065D7D6.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
#pragma optimize("s", on)
template std::_List_node<CIntelligentPointer<CThingBuilding> >* std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >::_M_create_node(const CIntelligentPointer<CThingBuilding>&);''')
t=rd('00512410'); t=t.replace('// Leaf: ??R\n','// Leaf: ??RCIsHouseLargerThan@@QBE_NPBVCThingBuilding@@0@Z\n'); wr('00512410',t)
t=rd('004773f1'); a=t.index('#define FABLE_RETAIL_DEF_CLASS_BASE\n'); b=t.index('CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const')
t=t[:a]+'''// Class: engine/CEngineLocalDetailLayerDef.h (Ego_r.pdb); its two vectors are copied out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CENGINELOCALDETAILLAYERDEF_COPY_CTOR
#include "stlport/fable_containers.h"
#include "engine/CEngineLocalDetailLayerDef.h"

CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef& other)
    : CParentDefClassBase(other)
    , SpacingFromLayer(other.SpacingFromLayer)
    , Objects(other.Objects)
{
}'''
t=t.replace('the first vector\'s copy constructor @ 0x00477428 (the manifest label "lua_stackspace" is\n// propagated), the object-def vector\'s copy constructor @ 0x004774D6 (CEngineLocalDetailObjectDef_vector_CopyAndResize)','vector<float>\'s copy constructor @ 0x00477428 and\n// vector<CEngineLocalDetailObjectDef>\'s @ 0x004774D6'); wr('004773f1',t)
