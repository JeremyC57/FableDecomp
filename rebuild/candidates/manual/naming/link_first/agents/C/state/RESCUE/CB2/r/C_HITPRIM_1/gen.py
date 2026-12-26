S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_HITPRIM_1/'
import subprocess,re
W=S+'wt_cb2_h/'; fs=subprocess.run("git ls-files rebuild/src/compiled",shell=True,cwd=W,capture_output=True,text=True).stdout.split(); F={f[-12:-4]:f for f in fs}
N='NHitLocations_CPhysicalPrimitive'; U='#define FABLE_RETAIL_'
IM=['NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR','NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS']
B=['CCHARSTRING','CDEFSTRINGTABLE']; T=['CCHARSTRING','CDEFSTRINGTABLE','CCLASS','DEF_CLASS_BASE','CTCBASE','CTCPHYSICSBASE','CTHING','CTHINGPHYSICAL','CTHINGGAMEOBJECT','CTHINGCREATUREBASE','CTHINGCREATUREBASE_COMBATRADIUS','CINTELLIGENTPOINTER']
TI=['engine/C3DVector.h','engine/CTCPhysicsBase.h','engine/CThingCreatureBase.h']
def d(l): return ''.join(U+x+'\n' for x in l)
def i(l): return ''.join('#include "%s"\n'%x for x in l)
def w(a,title,leaf,size,slot,notes,defs,inc,body,tab):
    h='// %s -- %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %d bytes%s.\n'%(title[0],title[1],leaf,a.upper(),size,', slot %d of the class table 0x%s'%(slot,tab) if slot is not None else '')
    open(R+'e/%s.cpp'%a,'w').write(h+''.join('// %s\n'%x for x in notes)+d(defs)+i(inc)+'\n'+body)
M,C,P='0125B9B0','0125BA4C','0125B9FC'
q='@NHitLocations@@'
V='ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@2M@Z'
hdr=lambda c:'engine/%s%s.h'%(N,c)
SP=['C3DVECTOR','C3DVECTOR_ISNONZERO_ZYX']+T+['NHITLOCATIONS_CPHYSICALPRIMITIVESPHERE_SHARED_BASE']+IM; SI=TI+[hdr('Sphere')]
CP=['C3DVECTOR','C3DVECTOR_ISNONZERO_ZYX']+T+IM+['NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_RADIUS']; CI=TI+['engine/CDefString.h',hdr('Cylinder')]
MI=['fable_string.h',hdr('Mesh')]; CS=['fable_string.h',hdr('Cylinder')]
def ns(b): return 'namespace NHitLocations {\n'+b+'}\n'
for a,c,p,s,sz in(('0067f790','Mesh',M,4,24),('0067fdb0','Sphere',P,12,31),('0067fdd0','Cylinder',C,16,31)):
    n='CPhysicalPrimitive'+c
    nt=['Name and access: both PDBs. Callee: operator new 0x00BFEA1A (%d bytes).'%s,'The default constructor is made by the compiler (both PDBs) and is expanded here: '+('it only stores the class table.' if c=='Mesh' else 'it stores the class table and'),]
    if c!='Mesh': nt.append('  constructs `BaseName` (index -1); the sizes are not set.')
    w(a,('NHitLocations::%s::Alloc() const'%n,'a new, empty primitive of the same class'),'?Alloc@%s@NHitLocations@@UBEPAVCPhysicalPrimitiveBase@2@XZ'%n,sz,1,nt,(SP if c=='Sphere' else B+IM),(SI if c=='Sphere' else MI if c=='Mesh' else CS),ns('CPhysicalPrimitiveBase* %s::Alloc() const\n{\n    return new %s;\n}\n'%(n,n)),p)
for a,c,p,par in(('0067f7b0','Mesh',M,'0067f790'),('0067f710','Sphere',P,'0067fdb0'),('0067f770','Cylinder',C,'0067fdd0')):
    n='CPhysicalPrimitive'+c
    open(R+'e/%s.cpp'%a,'w').write("// NHitLocations::%s::`scalar deleting destructor'(unsigned int) -- destroy, free when bit 0 is set, return this\n// Leaf: ??_G%s@NHitLocations@@UAEPAXI@Z\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, 31 bytes, slot 0 of the class table 0x%s.\n// Thin row: the compiler writes it beside the class table; the file of 0x%s does.\n#include \"../src/compiled/%s\"\n"%(n,n,a.upper(),p,par.upper(),F[par][len('rebuild/src/compiled/'):]))
for a,c,p in(('0067f5b0','Mesh',M),('0067f740','Cylinder',C)):
    n='CPhysicalPrimitive'+c
    w(a,('NHitLocations::%s::GetToken() const'%n,'the class name as a CCharString'),'?GetToken@%s@NHitLocations@@UBE?AVCCharString@@XZ'%n,25,2,['Name and access: both PDBs. Callee: CCharString::CCharString(const char*, long) 0x0099EBF0.'],B+IM,MI if c=='Mesh' else CS,ns('CCharString %s::GetToken() const\n{\n    return CCharString("%s", -1);\n}\n'%(n,n)),p)
for a,c,p,e,sz in(('0067f5d0','Mesh',M,'MESH',6),('0067f760','Cylinder',C,'CYLINDER',6)):
    n='CPhysicalPrimitive'+c
    w(a,('NHitLocations::%s::GetType() const'%n,'the kind of the primitive'),'?GetType@%s@NHitLocations@@UBE?AW4EPhysicalPrimitiveType@2@XZ'%n,sz,3,['Name and access: both PDBs.'],B+IM,MI if c=='Mesh' else CS,ns('EPhysicalPrimitiveType %s::GetType() const\n{\n    return PHYSICAL_PRIMITIVE_TYPE_%s;\n}\n'%(n,e)),p)
m='CPhysicalPrimitiveMesh'
w('00814b80',('NHitLocations::%s::Init(CPersistContext&, const CCharString&)'%m,'a mesh primitive has no parameters: returns true'),'?Init@%s@NHitLocations@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z'%m,5,4,['Name and access: both PDBs.'],B+IM,MI,ns('bool %s::Init(CPersistContext&, const CCharString&)\n{\n    return true;\n}\n'%m),M)
for a,f,cl,k,sl in(('00814b90','TransferBinaryIn','CMemoryDataInputStream','',5),('00814ba0','TransferBinaryOut','CDataOutputStream',' const',6)):
    w(a,('NHitLocations::%s::%s(%s&)%s'%(m,f,cl,k),'empty: a mesh primitive has no members'),'?%s@%s@NHitLocations@@U%sEXAAV%s@@@Z'%(f,m,'B' if k else 'A',cl),3,sl,['Name and access: both PDBs.'],B+IM,MI,ns('void %s::%s(%s&)%s\n{\n}\n'%(m,f,cl,k)),M)
w('00814bb0',('NHitLocations::%s::IsPosInside(const CThing&, const C3DVector&) const'%m,'returns false'),'?IsPosInside@%s@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z'%m,5,9,['Name and access: both PDBs.'],B+IM,MI,ns('bool %s::IsPosInside(const CThing&, const C3DVector&) const\n{\n    return false;\n}\n'%m),M)
w('00814bc0',('NHitLocations::%s::GetClosestPointToPos2D(const CThing&, const C3DVector&, C3DVector&) const'%m,"the position itself"),'?GetClosestPointToPos2D@%s@NHitLocations@@UBE?AVC3DVector@@ABVCThing@@ABV3@AAV3@@Z'%m,27,10,['Name and access: both PDBs.'],B+IM,MI,ns('C3DVector %s::GetClosestPointToPos2D(const CThing&, const C3DVector& pos, C3DVector&) const\n{\n    return pos;\n}\n'%m),M)
w('00815200',('NHitLocations::%s::GetBoundingSphere(const CThing&, C3DVector&, float&) const'%m,"the bounding sphere of the thing's physics"),'?GetBoundingSphere@%s@NHitLocations@@UBEXABVCThing@@AAVC3DVector@@AAM@Z'%m,25,11,['Name and access: both PDBs. Callee: CTCPhysicsBase::GetBoundingInfo 0x006AF640.'],T+IM,TI+[hdr('Mesh')],ns('void %s::GetBoundingSphere(const CThing& thing, C3DVector& centre, float& radius) const\n{\n    thing.GetPhysicsTC()->GetBoundingInfo(centre, radius);\n}\n'%m),M)
w('00815770',('NHitLocations::%s::GetFirstIntersectionWithTriangle(const CThing&, const std::vector<C3DVector>&, C3DVector&, C3DVector&, float) const'%m,'sweep the three edges of the triangle, first hit wins'),'?GetFirstIntersectionWithTriangle@%s@NHitLocations@@UBE_NABVCThing@@%s'%(m,V),174,8,['Name and access: both PDBs. Callee: GetFirstIntersectionWithFiniteLine through slot 7 (`call [eax+1Ch]`).','The edges are (2,0), (0,1), (1,2); the loop test is `i != 3` (`jne`), and the hit is copied out only when there is one.'],B+IM,MI,ns('''bool %s::GetFirstIntersectionWithTriangle(const CThing& thing, const std::vector<C3DVector>& triangle,
                                                              C3DVector& position, C3DVector& normal, float radius) const
{
    C3DVector hitPosition;
    C3DVector hitNormal;
    for (long i = 0; i != 3; ++i) {
        if (GetFirstIntersectionWithFiniteLine(thing, triangle[(i + 2) %% 3], triangle[(i + 3) %% 3], hitPosition, hitNormal, radius)) {
            position = hitPosition;
            normal = hitNormal;
            return true;
        }
    }
    return false;
}
'''%m),M)
ST=['CCHARSTRING','CDATAINPUTSTREAM','CDATAINPUTSTREAM_READ_ISVALIDPOSITION','CMEMORYDATAINPUTSTREAM','CDEFSTRING_TRANSFER']
STI=['fable_string.h','engine/C3DVector.h','engine/CMemoryDataInputStream.h']
OT=['CDATAOUTPUTSTREAM']; OI=['fable_string.h','engine/C3DVector.h','engine/CDataOutputStream.h']
def dd(*l):
    o=[]
    for x in l:
        for y in x:
            if y not in o:o.append(y)
    return o
for a,c,p,sz,t in(('00815620','Sphere',P,117,''),('008156a0','Cylinder',C,203,'    Height = stream.ReadFloat();\n')):
    n='CPhysicalPrimitive'+c
    w(a,('NHitLocations::%s::TransferBinaryIn(CMemoryDataInputStream&)'%n,'read the name of the dummy object, then the size'+('s' if t else '')),'?TransferBinaryIn@%s@NHitLocations@@UAEXAAVCMemoryDataInputStream@@@Z'%n,sz,5,['Name and access: both PDBs. Callees: CDefString::TransferBinaryIn 0x0044FC00, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0;','  CDataInputStream::Read is expanded here.'],dd(ST,SP if c=='Sphere' else B+IM),STI+(SI[1:] if c=='Sphere' else [hdr('Cylinder')]),ns('void %s::TransferBinaryIn(CMemoryDataInputStream& stream)\n{\n    BaseName.TransferBinaryIn(stream);\n    Radius = stream.ReadFloat();\n%s}\n'%(n,t)),p)
for a,c,p,sz,t in(('00814c10','Sphere',P,35,''),('00815010','Cylinder',C,46,'    stream.WriteFloat(Height);\n')):
    n='CPhysicalPrimitive'+c
    w(a,('NHitLocations::%s::TransferBinaryOut(CDataOutputStream&) const'%n,'write the name of the dummy object, then the size'+('s' if t else '')),'?TransferBinaryOut@%s@NHitLocations@@UBEXAAVCDataOutputStream@@@Z'%n,sz,6,['Name and access: both PDBs. Callees: CDataOutputStream::WriteSLONG 0x00993EB0, WriteFloat 0x00993EE0.','CDefString::TransferBinaryOut is expanded here.'],dd(OT,['CCREATUREDEF_TRANSFER'],SP if c=='Sphere' else B+IM),OI+(SI[1:] if c=='Sphere' else [hdr('Cylinder')]),ns('void %s::TransferBinaryOut(CDataOutputStream& stream) const\n{\n    BaseName.TransferBinaryOut(stream);\n    stream.WriteFloat(Radius);\n%s}\n'%(n,t)),p)
ln='?GetFirstIntersectionWithFiniteLine@%s@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@1AAV4@2M@Z'
a1='const CThing& thing, const C3DVector& start, const C3DVector& end,\n    C3DVector& position, C3DVector& normal, float) const\n'; a2='const CThing& thing, const std::vector<C3DVector>& triangle,\n    C3DVector& position, C3DVector& normal, float) const\n'
for a,sz,sl,f,ar,cl,cal in(('00814d10',127,7,'GetFirstIntersectionWithFiniteLine',a1,'start, end','0x00A58790'),('00814d90',122,8,'GetFirstIntersectionWithTriangle',a2,'triangle','0x00A58B50')):
    n='CPhysicalPrimitiveSphere'; lf=ln%n if sl==7 else '?%s@%s@NHitLocations@@UBE_NABVCThing@@%s'%(f,n,V)
    w(a,('NHitLocations::%s::%s(%s) const'%(n,f,'const CThing&, const C3DVector&, const C3DVector&, C3DVector&, C3DVector&, float' if sl==7 else 'const CThing&, const std::vector<C3DVector>&, C3DVector&, C3DVector&, float'),'test the sphere at its place in the world'),lf,sz,sl,['Name and access: both PDBs. Callees: GetSphereBase 0x00814C70, CThingCreatureBase::GetCombatRadius 0x00661F90,','  NBBBMaths::CSphere::%s %s. GetSphereRadius is expanded here; the last parameter is not used.'%(f,cal)],SP+['CSPHERE_INLINE_CTOR','CSPHERE_TRIANGLE'],SI+['engine/CSphere.h'],ns('bool %s::%s(%s{\n    C3DVector centre = GetSphereBase(thing);\n    NBBBMaths::CSphere sphere(centre, GetSphereRadius(thing));\n    return sphere.%s(%s, position, normal);\n}\n'%(n,f,ar,f,cl)),P)
for a,sz,sl,f,ar,cl,cal in(('00815ba0',158,7,'GetFirstIntersectionWithFiniteLine',a1,'start, end','0x00A59FD0'),('00815c40',153,8,'GetFirstIntersectionWithTriangle',a2,'triangle','0x00A593F0')):
    n='CPhysicalPrimitiveCylinder'; lf=ln%n if sl==7 else '?%s@%s@NHitLocations@@UBE_NABVCThing@@%s'%(f,n,V)
    w(a,('NHitLocations::%s::%s(%s) const'%(n,f,'const CThing&, const C3DVector&, const C3DVector&, C3DVector&, C3DVector&, float' if sl==7 else 'const CThing&, const std::vector<C3DVector>&, C3DVector&, C3DVector&, float'),'test the cylinder at its place in the world'),lf,sz,sl,['Name and access: both PDBs. Callees: GetCylinderBaseAndTop 0x008158D0, CThingCreatureBase::GetCombatRadius 0x00661F90,','  NBBBMaths::CCylinder::%s %s. GetCylinderRadius is expanded here; the last parameter is not used.'%(f,cal)],CP,CI+['engine/NBBBMaths_CCylinder.h'],ns('bool %s::%s(%s{\n    C3DVector base;\n    C3DVector top;\n    GetCylinderBaseAndTop(thing, base, top);\n    NBBBMaths::CCylinder cylinder(base, top, GetCylinderRadius(thing));\n    return cylinder.%s(%s, position, normal);\n}\n'%(n,f,ar,f,cl)),C)
n='CPhysicalPrimitiveSphere'
w('00814e10',('NHitLocations::%s::IsPosInside(const CThing&, const C3DVector&) const'%n,'is the position inside the sphere at its place in the world'),'?IsPosInside@%s@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z'%n,140,9,['Name and access: both PDBs. Callees: GetSphereBase 0x00814C70, CThingCreatureBase::GetCombatRadius 0x00661F90.','GetSphereRadius is expanded here; true and false have an exit each.'],SP,SI,ns('''bool %s::IsPosInside(const CThing& thing, const C3DVector& pos) const
{
    C3DVector centre = GetSphereBase(thing);
    float radius = GetSphereRadius(thing);
    float dx = pos.X - centre.X;
    float dy = pos.Y - centre.Y;
    float dz = pos.Z - centre.Z;
    if (dx * dx + dy * dy + dz * dz < radius * radius)
        return true;
    return false;
}
'''%n),P)
w('00814f90',('NHitLocations::%s::GetBoundingSphere(const CThing&, C3DVector&, float&) const'%n,'the sphere at its place in the world'),'?GetBoundingSphere@%s@NHitLocations@@UBEXABVCThing@@AAVC3DVector@@AAM@Z'%n,124,11,['Name and access: both PDBs. Callees: GetSphereBase 0x00814C70, CThingCreatureBase::GetCombatRadius 0x00661F90.','GetSphereRadius is expanded here.'],SP,SI,ns('void %s::GetBoundingSphere(const CThing& thing, C3DVector& centre, float& radius) const\n{\n    centre = GetSphereBase(thing);\n    radius = GetSphereRadius(thing);\n}\n'%n),P)
