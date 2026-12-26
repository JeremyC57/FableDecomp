exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_HITPRIM_1/gen.py').read())
import re
t=open(W+F['00816410']).read()
x=re.compile(r'class CPhysicalPrimitiveCylinder : public CPhysicalPrimitiveBase \{\npublic:.*?\n\};\n',re.S)
assert len(x.findall(t))==1
u=x.sub('',t).replace('#include "engine/NHitLocations_CPhysicalPrimitiveBase.h"\n','#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"\n')
k='#define FABLE_RETAIL_CCHARSTRING\n'; assert u.count(k)==1
u=u.replace(k,k+d(IM+['NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_RADIUS','NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_HEIGHT']))
open(R+'e/00816410.cpp','w').write(u)
body=re.search(r'void CPhysicalPrimitiveCylinder::GetCylinderBaseAndTop\(.*?\n\}\n',u,re.S)[0]
G=['CCHARSTRING','CDEFSTRINGTABLE','CDEFSTRING_EQUALS','CTCBASE','CTHING','CTHINGPHYSICAL','CTHINGGAMEOBJECT','CTHINGCREATUREBASE','CTHINGCREATUREBASE_COMBATRADIUS','CTHINGBASEDEF','CTCPHYSICSBASE','CRIGHTHANDEDSET','CRIGHTHANDEDSET_CTOR_INLINE','CTCGRAPHICAPPEARANCE_DUMMYOBJECT','C3DVECTOR']
GI=['fable_string.h','engine/C3DVector.h','engine/CRightHandedSet.h','engine/CDefString.h','engine/CThing.h','engine/CThingBaseDef.h','engine/CThingCreatureBase.h','engine/CTCPhysicsBase.h','engine/NGraphicAppearance_CTCGraphicAppearance.h']
CY=IM+['NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_RADIUS','NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_HEIGHT']
def old(a):  # head comments of the landed row that stay
    return open(W+F[a]).read().replace('\r','').rstrip()+'\n'
n='CPhysicalPrimitiveCylinder'
w('008158d0',('NHitLocations::%s::GetCylinderBaseAndTop(const CThing&, C3DVector&, C3DVector&) const'%n,'the axis of the cylinder at its place in the world'),'?GetCylinderBaseAndTop@%s@NHitLocations@@QBEXABVCThing@@AAVC3DVector@@1@Z'%n,0,None,['Name and access: both PDBs. Callees: CTCPhysicsBase::GetRHSet through slot 72, CDefString::operator== 0x005B3440,','  CDefStringTable::GetString 0x009D49B0, CTCGraphicAppearance::GetDummyObject 0x004C08C0. GetCylinderHeight is expanded here.','Without a dummy object the axis goes up from the base of the mesh; with one it goes up from the dummy object.'],G+CY,GI+[hdr('Cylinder')],ns(body),C)
g=re.search(r'void CPhysicalPrimitiveCylinder::GetBoundingSphere\(.*?\n\}\n',old('00815aa0'),re.S)[0]
w('00815aa0',('NHitLocations::%s::GetBoundingSphere(const CThing&, C3DVector&, float&) const'%n,'the middle of the axis, and half its diagonal'),'?GetBoundingSphere@%s@NHitLocations@@UBEXABVCThing@@AAVC3DVector@@AAM@Z'%n,0,11,['Name and access: both PDBs. Callees: GetCylinderBaseAndTop 0x008158D0, CThingCreatureBase::GetCombatRadius 0x00661F90.','GetCylinderHeight and GetCylinderRadius are expanded here.'],G+CY,['math.h']+GI+[hdr('Cylinder')],'#pragma intrinsic(sqrt)\n'+ns(g),C)
g=re.search(r'bool CPhysicalPrimitiveCylinder::IsPosInside\(.*?\n\}\n',old('00815ce0'),re.S)[0]
w('00815ce0',('NHitLocations::%s::IsPosInside(const CThing&, const C3DVector&) const'%n,'is the position inside the cylinder at its place in the world'),'?IsPosInside@%s@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z'%n,0,9,['Name and access: both PDBs. Callees: GetCylinderBaseAndTop 0x008158D0, CThingCreatureBase::GetCombatRadius 0x00661F90.','GetCylinderRadius is expanded here.'],G+CY,['math.h']+GI+[hdr('Cylinder')],'#pragma intrinsic(sqrt)\n'+ns(g),C)
g=re.search(r'C3DVector CPhysicalPrimitiveSphere::GetSphereBase\(.*?\n\}\n',old('00814c70'),re.S)[0].replace('GetDummyObject(BaseName, 0','GetDummyObject(BaseName.GetString(), 0')
w('00814c70',('NHitLocations::CPhysicalPrimitiveSphere::GetSphereBase(const CThing&) const','the centre of the sphere in the world'),'?GetSphereBase@CPhysicalPrimitiveSphere@NHitLocations@@QBE?AVC3DVector@@ABVCThing@@@Z',0,None,['Name and access: both PDBs. Callees: CDefString::operator== 0x005B3440, CDefStringTable::GetString 0x009D49B0,','  CTCGraphicAppearance::GetDummyObject 0x004C08C0. The place of the dummy object, or of the thing when there is none.'],G+['C3DVECTOR_ISNONZERO_ZYX','CINTELLIGENTPOINTER']+SP[-3:],GI+[hdr('Sphere')],ns(g),P)
r=re.search(r'void __fastcall CPhysicalPrimitiveInit::StatRegisterClass\(\).*?\n\}\n',old('0067f9b0'),re.S)[0]
w('0067f9b0',('CPhysicalPrimitiveInit::StatRegisterClass()','put one empty sphere, cylinder and mesh primitive into the list of prototypes'),'?StatRegisterClass@CPhysicalPrimitiveInit@@SIXXZ',520,None,['Name and access: both PDBs. Called once, from 0x0044E911.','Callees: operator new 0x00BFEA1A, vector<CCountedPointer<CPhysicalPrimitiveBase> >::_M_insert_overflow 0x0067FF30 (the growth path of push_back),','  operator delete 0x00BFE9BC; CCountedPointer<CPhysicalPrimitiveBase>::DeleteData 0x0067F650 is stored, not called.','Global: CPhysicalPrimitiveInit::RegisteredPrimitives 0x013BA888.'],SP,SI+[hdr('Cylinder'),hdr('Mesh'),'engine/CPhysicalPrimitiveInit.h'],r,'')
import subprocess
sz={}
for l in open(W+'rebuild/oracles/auto-re-candidates.tsv'):
    p=l.rstrip('\n').split('\t'); sz[p[0].lower().replace('0x','')]=p[2]
for a in('008158d0','00815aa0','00815ce0','00814c70'):
    q=R+'e/%s.cpp'%a; s=open(q).read().replace(', 0 bytes',', %s bytes'%sz.get(a,'?')); open(q,'w').write(s); print(a,sz.get(a))
s=open(R+'e/00815ce0.cpp').read()
for a_,b_ in(('axis.Length()','axis.GetAccurateMagnitude()'),('offset * axis;','offset.Dot(axis);'),('axis *= 1.0f / length;','axis *= 1.0f / length;'),('offset.MagSquared()','offset.GetSquaredMagnitude()')):
    assert s.count(a_)==1,a_; s=s.replace(a_,b_)
k='#define FABLE_RETAIL_C3DVECTOR\n'; assert s.count(k)==1
s=s.replace(k,k+d(['C3DVECTOR_ACCURATE_MAGNITUDE','C3DVECTOR_DOT_ORDERED_ZYX','C3DVECTOR_SQUAREDMAGNITUDE_ZYX','C3DVECTOR_SUBTRACT_ASSIGN'])); open(R+'e/00815ce0.cpp','w').write(s)
SPEC=''
PD=['STLP_LIST_BASE_OUTOFLINE','CPERSISTCONTEXT_PEEKPSYMBOLMAP','CSYMBOLMAP','CSYMBOLMAP_FINDSYMBOL','CDEFSTRING','CDEFSTRING_CTOR_SETSTRING','CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY','CPERSISTTRAITS_CDEFSTRING_TRANSFERIN_BODY','CPARSEDITEM','CCHARSTRING','CDEFSTRINGTABLE','CSTRINGPARSER','CPERSISTCONTEXT','CDATAOUTPUTSTREAM']
PIc=['engine/CStringParser.h','engine/CPersistContext.h','engine/CDataOutputStream.h','engine/CDefString.h','engine/CPersistTraits.h']
for a,c,p,dl in(('00816000','Sphere',P,[]),('00816150','Cylinder',C,[])):
    n='CPhysicalPrimitive'+c; o=old(a)
    g=re.search(r'bool (?:NHitLocations::)?CPhysicalPrimitive%s::Init\(.*?\n\}\n'%c,o,re.S)[0].replace('bool NHitLocations::','bool ')
    w(a,('NHitLocations::%s::Init(CPersistContext&, const CCharString&)'%n,'read the name of the dummy object and the size%s from the definition text; an empty text gives -1'%('' if c=='Sphere' else 's')),'?Init@%s@NHitLocations@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z'%n,int(sz[a]),4,['Name and access: both PDBs. Callees: CStringParser::CStringParser 0x00404720, SkipPastNextItemIfIs 0x009B9E00,','  CPersistTraits<CDefString>::TransferIn 0x007E3820, CPersistTraits<float>::TransferIn 0x0040F7E0.'],dd(PD,SP if c=='Sphere' else IM),PIc+(SI if c=='Sphere' else [hdr('Cylinder')]),SPEC+ns(g),p)
g=re.search(r'bool NHitLocations::CPhysicalPrimitiveMesh::GetFirstIntersectionWithFiniteLine\(.*?\n\}\n',old('00815070'),re.S)[0].replace('bool NHitLocations::','bool ').replace('thing.Physics;','thing.GetPhysicsTC();').replace('    CTCPhysicsBase* physics','    const CTCPhysicsBase* physics').replace('-hit.Normal','hit.Normal * -1.0f').replace('line.SquaredLength()','line.GetSquaredMagnitude()')
w('00815070',('NHitLocations::%s::GetFirstIntersectionWithFiniteLine(const CThing&, const C3DVector&, const C3DVector&, C3DVector&, C3DVector&, float) const'%m,'test the bounding sphere, then the physics mesh of the thing'),ln%m,int(sz['00815070']),7,['Name and access: both PDBs. Callees: GetBoundingSphere through slot 11, NBBBMaths::CSphere::GetFirstIntersectionWithFiniteLine 0x00A58790,','  CTCPhysicsBase::GetPhysicsMeshObject 0x006B0850, ~CPhysicsMeshObject 0x00A127D0.'],['C3DVECTOR','C3DVECTOR_SQUAREDMAGNITUDE_XYZ']+T+['CPHYSICSMESHOBJECT','CIVCOUNTEDPOINTER','CSPHERE_INLINE_CTOR']+IM,TI+['engine/CSphere.h','engine/CPhysicsMeshObject.h','engine/CMeshIntersectionData.h',hdr('Mesh')],ns(g),M)
