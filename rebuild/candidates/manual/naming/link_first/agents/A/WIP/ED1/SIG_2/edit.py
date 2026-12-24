"""edit.py ROOT : E1_SIG_2 texts: homes that are plain functions take their PDB signature together with all their callers"""
import sys,re,os,subprocess
sys.path.insert(0,os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from refparam import conv,body_ref
K=os.path.dirname(os.path.abspath(__file__))+'/'; root=sys.argv[1]; tx={}; F={}
def rd(p): return open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def g(a):
    if a not in tx:
        F[a]=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; src=F[a]
        if a=='00830dd0':
            assert not subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',F[a]]).returncode; src=os.environ['S']+'/research/RS3/rows/'+os.path.basename(F[a])
        tx[a]=rd(src)
    return tx[a]
def r(a,*prs):
    t=g(a)
    for q in prs:
        o,n,c=q if len(q)==3 else q+(1,)
        code=re.sub(r'(?m)^\s*//[^\n]*','',t); k=code.count(o) if '//' not in o else t.count(o)
        if (k!=c and t.count(o)!=c): print('LOOK',a,repr(o[:90]),k,t.count(o)); continue
        t=t.replace(o,n)
    tx[a]=t
def cv(a,name,pos):
    log=[]; tx[a]=conv(g(a),name,pos,log); print(a,[l[1] for l in log])
def seg(a,m0,name,pos):
    """conv only from marker m0 on"""
    t=g(a); assert t.count(m0)==1,(a,m0,t.count(m0)); i=t.index(m0); log=[]; tx[a]=t[:i]+conv(t[i:],name,pos,log); print(a,[l[1] for l in log])
# 00408C90 GetAssignedInputForAction (CActionInputControl&)
cv('00408c90','GetAssignedInputForAction',[2])
for a in ('0049124e','0064fb47','00651b04','00652fa4'): cv(a,'GetAssignedInputForAction',[2])
H='rebuild/include/engine/CUserProfileManager.h'; h=rd(H)
for o,n in (('?GetAssignedInputForAction@CUserProfileManager@@QAE_NW4EGameAction@@_NPAVCActionInputControl@@@Z','?GetAssignedInputForAction@CUserProfileManager@@QAE_NW4EGameAction@@_NAAVCActionInputControl@@@Z'),('bool passive, CActionInputControl* control);   // 0x00408C90','bool passive, CActionInputControl& control);   // 0x00408C90')):
    assert h.count(o)==1,o; h=h.replace(o,n)
# the persist traits (CMemoryDataInputStream&, T&)
r('004671ca',('void TransferBinaryIn(CMemoryDataInputStream* stream, CBrainBehaviour* value);','void TransferBinaryIn(CMemoryDataInputStream& stream, CBrainBehaviour& value);'))
seg('004671ca','void CPersistTraits<CBrainBehaviour>::TransferBinaryIn','CPersistTraits<CBrainBehaviour>::TransferBinaryIn',[0,1])
r('0046712b',('void TransferBinaryIn(CMemoryDataInputStreamReader* stream, CBrainBehaviour* value);','void TransferBinaryIn(CMemoryDataInputStream& stream, CBrainBehaviour& value);'),('traits.TransferBinaryIn(&stream, &out[i]);','traits.TransferBinaryIn(stream, out[i]);'))
r('004ea2c9',('    void TransferBinaryIn(CDataInputStream* stream, NGraphicAppearance::CReplaceableMeshes* value);','    void TransferBinaryIn(CMemoryDataInputStream& stream, NGraphicAppearance::CReplaceableMeshes& value);'),
 ('::TransferBinaryIn(CDataInputStream* stream, NGraphicAppearance::CReplaceableMeshes* value)','::TransferBinaryIn(CMemoryDataInputStream& stream, NGraphicAppearance::CReplaceableMeshes& value)'),('(CDataInputStreamReader*)stream;','(CDataInputStreamReader*)&stream;'),('value->','value.',3),
 ('template<class T> struct CPersistTraits;','class CMemoryDataInputStream;\ntemplate<class T> struct CPersistTraits;'))
r('004ea21e',('TransferBinaryIn(CMemoryDataInputStream* stream, NGraphicAppearance::CReplaceableMeshes* value);','TransferBinaryIn(CMemoryDataInputStream& stream, NGraphicAppearance::CReplaceableMeshes& value);'),('traits.TransferBinaryIn(PLoadStream, &value);','traits.TransferBinaryIn(*PLoadStream, value);',2))
r('00614af0',('    void TransferBinaryIn(CMemoryDataInputStream* stream, CTCInventoryMap::CUIMiniMapMarker* value);','    void TransferBinaryIn(CMemoryDataInputStream& stream, CTCInventoryMap::CUIMiniMapMarker& value);'))
seg('00614af0','void CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferBinaryIn','CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferBinaryIn',[0,1])
r('006194a0',('TransferBinaryIn(CMemoryDataInputStreamReader& stream, T* out) const;','TransferBinaryIn(CMemoryDataInputStream& stream, T& out);'),('traits.TransferBinaryIn(stream, &out[i]);','traits.TransferBinaryIn(stream, out[i]);'),
 ('struct CUIMiniMapMarker {','class CTCInventoryMap { public:\nclass CUIMiniMapMarker { public:'),('        Angle = 0;\n    }\n};','        Angle = 0;\n    }\n};\n};'),('<CUIMiniMapMarker>','<CTCInventoryMap::CUIMiniMapMarker>',2))
r('0067f870',('enum EPhysicalPrimitiveType { PHYSICAL_PRIMITIVE_NONE = 0 };\n\nnamespace NHitLocations {\n','namespace NHitLocations {\nenum EPhysicalPrimitiveType { PHYSICAL_PRIMITIVE_NONE = 0 };\n'),('SetPPrimitiveFromType(EPhysicalPrimitiveType type);','SetPPrimitiveFromType(NHitLocations::EPhysicalPrimitiveType type);'),
 ('value->SetPPrimitiveFromType((EPhysicalPrimitiveType)type)','value.SetPPrimitiveFromType((NHitLocations::EPhysicalPrimitiveType)type)'),('value->PPrimitive->TransferBinaryIn(stream);','value.PPrimitive->TransferBinaryIn((CDataInputStream*)&stream);'),
 ('(CDataInputStream* stream, CPhysicalPrimitiveInit* value)','(CMemoryDataInputStream& stream, CPhysicalPrimitiveInit& value)',2),('((CDataInputStreamReader*)stream)->Read','((CDataInputStreamReader*)&stream)->Read'),('template<class T> struct CPersistTraits;','class CMemoryDataInputStream;\ntemplate<class T> struct CPersistTraits;'))
r('00458833',('TransferBinaryIn(CMemoryDataInputStream* stream, CPhysicalPrimitiveInit* value);','TransferBinaryIn(CMemoryDataInputStream& stream, CPhysicalPrimitiveInit& value);'),('traits.TransferBinaryIn(PLoadStream, &value);','traits.TransferBinaryIn(*PLoadStream, value);'))
r('0067f810',('SetPPrimitiveFromType(long type);','SetPPrimitiveFromType(NHitLocations::EPhysicalPrimitiveType type);'),('SetPPrimitiveFromType(long type)\n','SetPPrimitiveFromType(NHitLocations::EPhysicalPrimitiveType type)\n'))
r('006859f0',('TransferOut(CPersistContext*,CCharString&,const T&);','TransferOut(CPersistContext&,CCharString&,const T&);'),('::TransferOut(CPersistContext* context,CCharString& text,','::TransferOut(CPersistContext& context,CCharString& text,'),('(*context, text, number)','(context, text, number)',4),('(CPersistContext*,CCharString&,const COpinion','(CPersistContext&,CCharString&,const COpinion'))
r('006859b0',('TransferOut(CPersistContext& context, CCharString& out, T* value);','TransferOut(CPersistContext& context, CCharString& out, const T& value);'),('traits.TransferOut(context, out, TransferableValue);','traits.TransferOut(context, out, *TransferableValue);'))
r('006c78f0',('    void TransferOut(CPersistContext& context, CCharString& out, const std::pair<T1, T2>* value) const\n','    void TransferOut(CPersistContext& context, CCharString& out, std::pair<T1, T2>& value)\n'),('&value->first','&value.first'),('&value->second','&value.second'))
r('009e7f00',('TransferOut(CPersistContext* context, CCharString* out, T* value);','TransferOut(CPersistContext& context, CCharString& out, T& value);'),('TransferOut(CPersistContext* context, CCharString* out, C2DVector* value)','TransferOut(CPersistContext& context, CCharString& out, C2DVector& value)',2),('*out +=','out +=',5),('value->','value.',2))
r('00800430',('TransferOut(CPersistContext& context, CCharString& out, T* value);','TransferOut(CPersistContext& context, CCharString& out, T& value);'),('traits.TransferOut(context, out, TransferableValue);','traits.TransferOut(context, out, *TransferableValue);'))
r('0040fa20',('TransferOut(CPersistContext* context, CCharString* out, C2DVector* value);','TransferOut(CPersistContext& context, CCharString& out, C2DVector& value);'),('CPersistTraits<C2DVector>().TransferOut((&context), (&out), &value.ControlDirection);','CPersistTraits<C2DVector>().TransferOut(context, out, value.ControlDirection);'))
# 00637980 / 00637A10: the node and the cell of namespace NThingMap
t=g('00637980'); i=t.index('struct CMapwhoNode;'); tx['00637980']=t[:i]+'''class CTCMapwho;
#include "engine/C2DCoordI.h"
#include "engine/C2DExtentsI.h"
#include "engine/NThingMap_CThingMap.h"       // NThingMap::CThingMapCell, CMapwhoNode

namespace NThingMap {
class CThingMapManager {
protected:
    void RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node);
};

void CThingMapManager::RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node)
{
    if (node.PNext != 0)
        node.PNext->PPrevious = node.PPrevious;
    if (node.PPrevious != 0)
        node.PPrevious->PNext = node.PNext;
    else if (cell.PFirstNode == &node)
        cell.PFirstNode = node.PNext;
    node.PPrevious = 0;
    node.PNext = 0;
    node.PCell = 0;
}
}
'''
r('00637a10',('struct CThingMapCell;\nstruct CMapwhoNode {','namespace NThingMap {\nclass CThingMapCell;\nclass CMapwhoNode { public:'),('class CTCMapwho { public:','}\nusing NThingMap::CMapwhoNode;\nclass CTCMapwho { public:'),
 ('    void RemoveMapwhoNodeFromCell(CThingMapCell* cell, CMapwhoNode* node);   // 0x00637980\n','protected:\n    void RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node);   // 0x00637980\npublic:\n'))
tx['00637a10']=re.sub(r'RemoveMapwhoNodeFromCell\(mapwho\.(\w+)\.PCell, &mapwho\.\1\);',r'RemoveMapwhoNodeFromCell(*mapwho.\1.PCell, mapwho.\1);',tx['00637a10'])
cv('00638540','Init',[0]); r('00507c30',('PThingMapManager->Init(&World,','PThingMapManager->Init(World,'))
# 00663510 InitialiseMovementSpeed (protected, const)
r('00663510',('    CAnimationEntry* GetAnimFromName(const CCharString& name, long index);','    const CAnimationEntry& GetAnimFromName(const CCharString& name, long index) const;'),('    void InitialiseMovementSpeed(float& speed, const CCharString& animName);\n','protected:\n    void InitialiseMovementSpeed(float& speed, const CCharString& animName) const;\n'),
 ('::InitialiseMovementSpeed(float& speed, const CCharString& animName)\n','::InitialiseMovementSpeed(float& speed, const CCharString& animName) const\n'),('CAnimationEntry* entry = GetAnimFromName(animName, 0);','const CAnimationEntry& entry = GetAnimFromName(animName, 0);'),('entry->AnimIndex','entry.AnimIndex'))
for a in ('006a9a00','006a9b70','006a9bc0'):
    r(a,('    void InitialiseMovementSpeed(float* speed, const CCharString& name);   // 0x00663510\n','protected:\n    void InitialiseMovementSpeed(float& speed, const CCharString& name) const;   // 0x00663510\n')); tx[a]=re.sub(r'InitialiseMovementSpeed\(&(\w+),',r'InitialiseMovementSpeed(\1,',tx[a])
r('00830dd0',('    void InitialiseMovementSpeed(float* speed, const CCharString& name);   // 0x00663510 (CThingCreatureBase)\n',''),('    bool HasAnim(const CCharString&, const CAnimFilterBase&) const;   // 0x00662C70\n','    bool HasAnim(const CCharString&, const CAnimFilterBase&) const;   // 0x00662C70\nprotected:\n    void InitialiseMovementSpeed(float& speed, const CCharString& name) const;   // 0x00663510\n'),
 ('InitialiseMovementSpeed(&MaxFlyingSpeed, flyAnim)','InitialiseMovementSpeed(MaxFlyingSpeed, flyAnim)'))
# 006B7760 CGameMap, 008F63C0 CHeightMap
r('006b7760',('class C2DCoordI { public:\n    long X;\n    long Y;\n};','class CGameMapInit { public:                       // 8 bytes (PDB)\n    long SizeX;\n    long SizeY;\n};'),('    CGameMap(CWorld* world, CMap* map, const C2DCoordI& size);\n    private:','    private:\n    CGameMap(CWorld& world, CMap& map, const CGameMapInit& size);'),
 ('CGameMap::CGameMap(CWorld* world, CMap* map, const C2DCoordI& size)','CGameMap::CGameMap(CWorld& world, CMap& map, const CGameMapInit& size)'),(', Map(map)',', Map(&map)'),(', World(world)',', World(&world)'))
tx['006b7760']=tx['006b7760'].replace('size.X','size.SizeX').replace('size.Y','size.SizeY')
r('0081ee00',('    CGameMap(CWorld* world, CMap* map, CGameMapInit* init);   // 0x006B7760','private: friend class CMap;\n    CGameMap(CWorld& world, CMap& map, const CGameMapInit& init);   // 0x006B7760'),('new CGameMap(m_pWorld, this, &init)','new CGameMap(*m_pWorld, *this, init)'))
r('008f63c0',('struct SHeightMapSize {','class CHeightMapInit { public:'),(': World(world)',': World(&world)'),(', Map(map)',', Map(&map)')); tx['008f63c0']=tx['008f63c0'].replace('SHeightMapSize','CHeightMapInit').replace('CHeightMap(CWorld* world, CMap* map,','CHeightMap(CWorld& world, CMap& map,')
r('0081ed90',('CHeightMap(CWorld* world, CMap* map,','CHeightMap(CWorld& world, CMap& map,'),('new CHeightMap(World, this, init)','new CHeightMap(*World, *this, init)'))
# 008803E0 HasSphereSphereCollidedAt (protected, const)
P='HasSphereSphereCollidedAt(const CTCPhysicsBase* other, const C3DVector& pos, CPhysicsCollideResponse* response) const'; Q='HasSphereSphereCollidedAt(const CTCPhysicsBase& other, const C3DVector& pos, CPhysicsCollideResponse& response) const'
r('008803e0',('    bool '+P+';','protected:\n    bool '+Q+';'),('CTCPhysicsBase::'+P,'CTCPhysicsBase::'+Q)); tx['008803e0']=tx['008803e0'].replace('other->','other.').replace('response->','response.')
r('00880510',('    bool '+Q+';','protected:\n    bool '+Q+';'),('HasSphereSphereCollidedAt(const CTCPhysicsBase& other, const C3DVector& from,','HasSphereSphereCollidedFromTo(const CTCPhysicsBase& other, const C3DVector& from,',2))
tx['00880510']='// Leaf: ?HasSphereSphereCollidedFromTo@CTCPhysicsBase@@IBE_NABV1@ABVC3DVector@@1AAVCPhysicsCollideResponse@@@Z\n// Naming: the form with two positions is HasSphereSphereCollidedFromTo in Ego_r and FableWin (protected); HasSphereSphereCollidedAt is 0x008803E0.\n'+tx['00880510'].replace('// CTCPhysicsBase::HasSphereSphereCollidedAt(const CTCPhysicsBase& other, const C3DVector& from','// CTCPhysicsBase::HasSphereSphereCollidedFromTo(const CTCPhysicsBase& other, const C3DVector& from')
r('00880730',('    bool HasSphereSphereCollidedAt(const','    protected:\n    bool HasSphereSphereCollidedAt(const'),('    virtual bool HasCollidedWithThingFromTo','    public:\n    virtual bool HasCollidedWithThingFromTo'))
# 0088BA40 ForceReset (CBrainOutput&), and its overload without parameters 0x0088BB60 under its PDB name
r('0088ba40',('ForceReset(CBrainOutput* output)','ForceReset(CBrainOutput& output)',2),('*output = Output;','output = Output;'))
r('008326a0',('    bool ForceReset(CBrainOutput* output);','    bool ForceReset(CBrainOutput& output);'),('GetBrain()->ForceReset(&output)','GetBrain()->ForceReset(output)'),('public:\n    bool UpdateBrain(long dt, CBrainOutput* output);   // 0x006D5A90\n    protected:\n','    bool UpdateBrain(long dt, CBrainOutput& output);   // 0x006D5A90\n'),('UpdateBrain((long)dt, &output)','UpdateBrain((long)dt, output)'))
r('0088bb60',('struct CAIBrain_0088bb60 {','class CAIBrain { public:'),('    bool ForceReset(CBrainOutput* output);         // 0x0088BA40\n    void ForceResetWithOutput();\n','    bool ForceReset(CBrainOutput& output);         // 0x0088BA40\n    void ForceReset();                             // ?ForceReset@CAIBrain@@QAEXXZ (Ego_r and FableWin)\n'),
 ('void CAIBrain_0088bb60::ForceResetWithOutput()\n','void CAIBrain::ForceReset()\n'),('ForceReset(&output);','ForceReset(output);'))
tx['0088bb60']='// Leaf: ?ForceReset@CAIBrain@@QAEXXZ\n'+tx['0088bb60'].replace('// CAIBrain_0088bb60::ForceResetWithOutput() --','// CAIBrain::ForceReset() --').replace('CAIBrain::ForceReset(CBrainOutput*)','CAIBrain::ForceReset(CBrainOutput&)')
# 0091DB50 GetEnemy (protected, const, CThingCreatureBase*)
r('0091db50',('    CThing* GetEnemy();\n};','protected:\n    CThingCreatureBase* GetEnemy() const;\n};'),('CThing* CAIStateGroup_EnemyCreatureBase::GetEnemy()\n','CThingCreatureBase* CAIStateGroup_EnemyCreatureBase::GetEnemy() const\n'),('    return result;\n','    return (CThingCreatureBase*)result;\n'),('class CThingAICreature;','class CThingAICreature;\nclass CThingCreatureBase;'))
for a in ('0091dd30','0095a2c0'): tx[a]=re.sub(r'( +)CThingCreatureBase\* GetEnemy\(\); +// 0x0091DB50\n',r'protected:\n\1CThingCreatureBase* GetEnemy() const;   // 0x0091DB50\npublic:\n',g(a)); assert 'GetEnemy() const;' in tx[a]
r('009f1650',('AddEvent(const CGameEvent& event)','AddEvent(const CGameEvent* event)',2)); tx['009f1650']=tx['009f1650'].replace('= event;','= *event;').replace('event.','event->')
cv('00a5c300','GFClear4DVectors',[2])
for a in ('00880800',):
    p=K+'fix/%s.cpp'%a; g(a)
    if os.path.exists(p): tx[a]=rd(p)
H2='rebuild/include/engine/CTCPhysicsBase.h'; h2=rd(H2); o='    const C3DVector& GetPosition() const { return Position; }\n'; i=h2.index(o); assert i<h2.index('#ifdef FABLE_RETAIL_CTCPHYSICSBASE_INTERPOLATED_POSITION\n')
h2=h2[:i]+'''#ifdef FABLE_RETAIL_CTCPHYSICSBASE_SPHERESPHERE
    // Retail opt-in (row 0x00880800): Ego_r.pdb / FableWin.pdb ?HasSphereSphereCollidedAt@CTCPhysicsBase@@IBE_NABV1@ABVC3DVector@@AAVCPhysicsCollideResponse@@@Z
    // (protected, 0x008803E0). Declaration only.
protected:
    bool HasSphereSphereCollidedAt(const CTCPhysicsBase& other, const C3DVector& pos, CPhysicsCollideResponse& response) const;   // 0x008803E0
public:
#endif
'''+h2[i:]
open_h2=lambda: (os.makedirs(os.path.dirname(root+'/'+H2),exist_ok=True),open(root+'/'+H2,'w',encoding='utf-8',errors='surrogateescape',newline='').write(h2))
open_h2()
# CMap: scripted map brushes (0081E7B0, 008203A0 released by C)
r('0081e7b0',('    long GetMemoryFootprint();\n','    long GetMemoryFootprint() const;\n'),('long CMap::GetMemoryFootprint()\n','long CMap::GetMemoryFootprint() const\n'))
t=g('008203a0'); t=t.replace('    void ApplyScriptedMapBrushUpdate(float amount, CScriptedMapBrush* brush);\n','protected:\n    void ApplyScriptedMapBrushUpdate(float amount, const CScriptedMapBrush& brush);\npublic:\n')
i=t.index('void CMap::ApplyScriptedMapBrushUpdate('); b=t[i:].replace('CScriptedMapBrush* brush)','const CScriptedMapBrush& brush)',1).replace('brush->','brush.')
b=re.sub(r'(UpdateBrush\w+)\(brush\)',r'\1(brush)',b); t=t[:i]+b
t=re.sub(r'(void UpdateBrush\w+\()CScriptedMapBrush\* brush',r'\1const CScriptedMapBrush& brush',t); tx['008203a0']=t
r('00820ab0',('CScriptedMapBrush* GetScriptedMapBrush(const CCharString& name);  ','CScriptedMapBrush& GetScriptedMapBrush(const CCharString& name);  '),('    void ApplyScriptedMapBrushUpdate(float progress, CScriptedMapBrush* brush);   // 0x008203A0\n    protected:\n','    protected:\n    void ApplyScriptedMapBrushUpdate(float progress, const CScriptedMapBrush& brush);   // 0x008203A0\n'),
 ('CScriptedMapBrush* brush = GetScr','CScriptedMapBrush& brush = GetScr'),('brush->','brush.',2))
t=g('00820b80'); i=t.index('void* FindRef_CMap_GetScriptedMapBrush_1()'); j=t.index('void CMap::ApplyScriptedMapBrush(const CCharString& name, bool overTime)')
t=t[:i].replace('    CScriptedMapBrush* GetScriptedMapBrush(','    CScriptedMapBrush& GetScriptedMapBrush(').replace('    void ApplyScriptedMapBrushUpdate(float amount, CScriptedMapBrush* brush);   // 0x008203A0\n','protected:\n    void ApplyScriptedMapBrushUpdate(float amount, const CScriptedMapBrush& brush);   // 0x008203A0\npublic:\n')+t[j:].replace('CScriptedMapBrush* brush =','CScriptedMapBrush& brush =').replace('brush->','brush.')
tx['00820b80']=t.replace('GetBrushName()','GetName()')
for a in ('0081e960','00820c90','004fe510','0088f480'): g(a); tx[a]=rd(K+'fix/%s.cpp'%a)
HX={}
def hx(p,*prs):
    s=rd(p)
    for o,n in prs: assert s.count(o)==1,(p,o[:60],s.count(o)); s=s.replace(o,n)
    HX[p]=s
hx('rebuild/include/engine/CMap.h',('#else\n    unsigned char CachedVolumes[4],ScriptedMapBrushes[4],ScriptedMapBrushUpdateAreas[12];\n','''#elif defined(FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES)
    // Opt-in (rows 0x0081E960 / 0x00820C90 / 0x004FE510): Ego_r.pdb's list<CScriptedMapBrush> typed (STLport, one pointer: same offset; the includer
    // brings engine/CScriptedMapBrush.h where it uses the list) and three public members of both PDBs, declarations only.
    unsigned char CachedVolumes[4];
    std::list<CScriptedMapBrush> ScriptedMapBrushes;                     // +0x0c
    unsigned char ScriptedMapBrushUpdateAreas[12];
public:
    CScriptedMapBrush& GetScriptedMapBrush(const CCharString& name);     // 0x0081E960
    void ApplyScriptedMapBrush(const CCharString& name, bool over_time); // 0x00820B80
    void ApplyAllScriptedMapBrushes();                                   // 0x00820C90
protected:
#else
    unsigned char CachedVolumes[4],ScriptedMapBrushes[4],ScriptedMapBrushUpdateAreas[12];
'''),('class CGameDefinitionManager;class CWorld;\n','class CGameDefinitionManager;class CWorld;\n#ifdef FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES\n#include "stlport/fable_containers.h"\nclass CCharString;\n#endif\n'))
hx('rebuild/include/engine/CWorldMap.h',('#ifdef FABLE_RETAIL_CWORLDMAP_REGISTERSCRIPTEDMAPBRUSH\n','''#ifdef FABLE_RETAIL_CWORLDMAP_APPLYSCRIPTEDMAPBRUSH
    // Opt-in (rows 0x004FE510 / 0x0088F480): Ego_r.pdb and FableWin.pdb ?ApplyScriptedMapBrush@CWorldMap@@QAEXABVCCharString@@_N@Z. Declaration only.
    void ApplyScriptedMapBrush(const CCharString& name, bool apply);                // 0x004FE510
#endif
#ifdef FABLE_RETAIL_CWORLDMAP_REGISTERSCRIPTEDMAPBRUSH
'''))
for q,s in HX.items(): os.makedirs(os.path.dirname(root+'/'+q),exist_ok=True); open(root+'/'+q,'w',encoding='utf-8',errors='surrogateescape',newline='').write(s)
for a,t in tx.items():
    os.makedirs(os.path.dirname(root+'/'+F[a]),exist_ok=True); open(root+'/'+F[a],'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
os.makedirs(os.path.dirname(root+'/'+H),exist_ok=True); open(root+'/'+H,'w',encoding='utf-8',errors='surrogateescape',newline='').write(h)
if root=='.': open(K+'rows.txt','w').write('\n'.join(sorted(tx))+'\n')
print(len(tx),'rows')
