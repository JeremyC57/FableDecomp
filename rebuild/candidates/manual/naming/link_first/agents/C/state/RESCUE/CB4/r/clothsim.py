# in/O_PRIMMAN: the cloth simulation classes as one unit (row 00b81ad0), all other rows thin. Runs after primman.py
import re,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'; src=open(L+'r/shader1.py').read()
exec(src[:src.index('for C,UP,cto')]); K=L+'in/O_PRIMMAN/'; H=K+'hdr/'; O=K+'src/'
s2=open(L+'r/ldet.py').read(); i=s2.index('def thin('); exec(s2[i:s2.index('SD=')]); SD="`scalar deleting destructor'(unsigned int)"
ed('CEngineSimulationBase.h',[('''protected:
#ifdef FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
''','''protected:
#ifdef FABLE_RETAIL_CENGINESIMULATIONBASE_CTOR
    // Opt-in (row 0x00B80900): Ego_r.pdb 0x00A28B10 and FableWin.pdb 0x02D79AC0 ??0CEngineSimulationBase@@IAE@XZ (protected). Declaration only.
    CEngineSimulationBase();
#endif
#if defined(FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33) || defined(FABLE_RETAIL_CENGINESIMULATIONBASE_CTOR)
''')])
ed('CEngineSimulationManager.h',[('''private:
    std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > FullUpdateOnlySimulationInfoList;   // +0x10
''','''#ifdef FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET
    // Opt-in (row 0x00B80900): FableWin.pdb 0x02D79B40 ?GetNextSimStepOffset@CEngineSimulationManager@@QAEEXZ, expanded in retail
    // (0x00B8090F: the old byte +0x1c is returned, the member grows by one). No layout change.
    unsigned char GetNextSimStepOffset() { return NextSimStepOffset++; }
#endif
private:
    std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > FullUpdateOnlySimulationInfoList;   // +0x10
''')])
def new(C,B,P,tab,ctor,n,rs,cs,extra):
    U=C.upper()
    open(H+C+'.h','w').write(f'''#ifndef FABLE_ENGINE_{U}_H
#define FABLE_ENGINE_{U}_H
// {C}: RTTI .?AV{C}@@ : {B}; class table 0x{tab} ({n} slots), sizeof 0xB4 (no members of its own).
// Functions with their access from Ego_r.pdb and FableWin.pdb. Both PDBs name the destructor UAE; it is written by the compiler, so it is not declared.
#include "engine/{B}.h"
class C3DPrimitive2;
class C3DMesh2;
class C3DAnimationBlendState;
class {P};
{extra[0]}class {C} : public {B} {{
public:
    {C}(const C3DMeshInfo* mesh_info, unsigned long primitive_index, {P}* owner);   // 0x{ctor}
{rs}{extra[1]}protected:
    virtual bool CalcAndSetRunState();                                   // slot 8  0x{cs}
}};
FABLE_STATIC_ASSERT(sizeof({C}) == 0xB4);
#endif
''')
run=lambda a:f'    virtual void RunSimulation();                                        // slot 6  0x{a}\n'
R2='    virtual void Render(const C3DPrimitive2&, const CEngineSubPrimitiveAnimatedMesh&, const C3DMesh2&, const C3DAnimationBlendState&,\n        const C3DAnimationBlendState&, float, const CMatrix3x4&, ERenderPassType);   // slot 9  0x%s\n'
INC='#include "engine/CEngineRenderEnums.h"\nclass CEngineSubPrimitiveAnimatedMesh;\n'
new('CEngineClothSimulationStaticMesh','CEngineClothSimulationMeshBase','CEngineInternalPrimitiveStaticMesh','012A3998','00B81EA0',9,run('00B81F30'),'00B81180',('',''))
new('CEngineClothSimulationAnimatedMesh','CEngineClothSimulationMeshBase','CEngineInternalPrimitiveAnimatedMesh','012A39C0','00B81ED0',10,run('00B82100'),'00B81230',(INC,R2%'00B814B0'))
new('CEngineClothSimulation2DAnimatedMesh','CEngineClothSimulationAnimatedMesh','CEngineInternalPrimitiveAnimatedMesh','012A39EC','00B81F00',10,'','00B80780',('',R2%'00B81640'))
DEF=['CCHARSTRING','CENGINEINTERNALPRIMITIVEBASE_ATTACHED','CENGINEPRIMITIVEHANDLE','CENGINEPRIMITIVEHANDLE_DTOR','CENGINEPERSISTENTPRIMITIVEBASE','CENGINEINTERNALPRIMITIVEOCCLUSIONBASE','CENGINEINTERNALPRIMITIVESTATICMESH','CENGINEINTERNALPRIMITIVEANIMATEDMESH','CENGINESIMULATIONBASE_CTOR','CENGINESIMULATIONMANAGER','CENGINESIMULATIONMANAGER_MEMBERS','CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET','CENGINECOMPONENT','CIVCOUNTEDPOINTER','CIVCOUNTEDPOINTER_CONVERT','STLP_LIST','C3DVECTOR','DEF_CLASS_BASE','CMATRIX3X4_SETIDENTITY','STLP_DESTROY_AUX_NOINLINE_FASTCALL']
t=open(glob.glob('rebuild/src/compiled/*/*/*_00b81ad0.cpp')[0]).read().replace('\r\n','\n'); head=t[:t.index('\nclass C3DMeshInfo;')+1]
head=re.sub(r'(?m)^// Shape:.*(\n//   .*)*\n','''// Shape: the vector is empty; the three arguments go into the initialiser list; the matrices are set to identity in the body
//   (Current, Inverse, Last: retail's store order).
''',head); head=re.sub(r'(?m)^// NF181.*(\n//  .*)*\n','',head)
head=re.sub(r'(?m)^// Layout \(retail;.*(\n//   .*)*\n','// Layout: engine/CEngineClothSimulationMeshBase.h.\n',head)
head=head.replace('refs','RunState').replace('the physics settings\n','the simulation manager\n').replace('(simulation id counter byte +0x1c)','(NextSimStepOffset +0x1c)')
open(O+'00b81ad0.cpp','w').write(head+'''// Unit: the simulation classes stand in this one file, as in the original: 0x00B80900, 0x00B81AD0, 0x00B81E60, 0x00B81EA0, 0x00B81ED0, 0x00B81F00.
//   The rows of the others, and of the deleting destructors, include this file (Option S).
'''+''.join(f'#define FABLE_RETAIL_{d}\n' for d in DEF)+'''#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineSimulationManager.h"
#include "engine/CEngineClothSimulationStaticMesh.h"
#include "engine/CEngineClothSimulation2DAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveStaticMesh.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"

namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68, Ego_d.pdb

CEngineSimulationBase::CEngineSimulationBase()                          // 0x00B80900
    : RunState(RUNSTATE_STOPPED), SimStepOffset(NEngineInternal::GPSimulationManager->GetNextSimStepOffset())
{
}

CEngineClothSimulationMeshBase::CEngineClothSimulationMeshBase(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveMeshBase* owner)
    : MeshInfo(mesh_info), PrimitiveIndex(primitive_index), Owner(owner)
{
    CurrentTransform.SetIdentity();
    InverseTransform.SetIdentity();
    LastTransform.SetIdentity();
}

CEngineClothSimulationMeshBase::~CEngineClothSimulationMeshBase()       // 0x00B81E60
{
    ClearParticleSims();
}

CEngineClothSimulationStaticMesh::CEngineClothSimulationStaticMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveStaticMesh* owner)
    : CEngineClothSimulationMeshBase(mesh_info, primitive_index, owner)   // 0x00B81EA0
{
}

CEngineClothSimulationAnimatedMesh::CEngineClothSimulationAnimatedMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveAnimatedMesh* owner)
    : CEngineClothSimulationMeshBase(mesh_info, primitive_index, owner)   // 0x00B81ED0
{
}

CEngineClothSimulation2DAnimatedMesh::CEngineClothSimulation2DAnimatedMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveAnimatedMesh* owner)
    : CEngineClothSimulationAnimatedMesh(mesh_info, primitive_index, owner)   // 0x00B81F00
{
}
''')
M='@@QAE@PBVC3DMeshInfo@@KPAVCEngineInternalPrimitive%sMesh@@@Z'
def T(r,c,leaf,what,note): thin(r,c,leaf,'00b81ad0',what,note)
T('00b80900','CEngineSimulationBase','??0CEngineSimulationBase@@IAE@XZ','CEngineSimulationBase()','protected in Ego_r.pdb (0x00A28B10) and FableWin.pdb (0x02D79AC0); CEngineClothSimulationMeshBase expands it.')
for r,c,p,tb in(('00b81ea0','StaticMesh','Static','012A3998'),('00b81ed0','AnimatedMesh','Animated','012A39C0'),('00b81f00','2DAnimatedMesh','Animated','012A39EC')):
    c='CEngineClothSimulation'+c; T(r,c,'??0'+c+M%p,f'{c}(const C3DMeshInfo*, unsigned long, CEngineInternalPrimitive{p}Mesh*)',f'class table 0x{tb}.')
T('00b81e60','CEngineClothSimulationMeshBase','??1CEngineClothSimulationMeshBase@@UAE@XZ','~CEngineClothSimulationMeshBase()','''57 bytes: ClearParticleSims, then the vector's destructor.
// Name: it stands between ClearParticleSims 0x00B81D60 and the constructor 0x00B81EA0, as in Ego_r.pdb (0x00A2AAB0, 0x00A2AF30, 0x00A2AF90).
//   The unit writes this destructor there, and the call of the deleting destructor 0x00B84170 goes to it.''')
T('00b84030','CEngineClothSimulationAnimatedMesh','??1CEngineClothSimulationAnimatedMesh@@UAE@XZ','~CEngineClothSimulationAnimatedMesh()','''57 bytes, written by the compiler, the base class destructor expanded.
// Name: the unit writes it, and the deleting destructor 0x00B841E0 of the 2D class calls it (the destructor of the 2D class is expanded there).
//   FableWin.pdb 0x02D7B420 ??1CEngineClothSimulationAnimatedMesh@@UAE@XZ.''')
for r,c,tb in(('00b829d0','CEngineSimulationBase','012A38FC'),('00b84120','CEngineClothSimulationMeshBase','012A3924'),('00b84170','CEngineClothSimulationStaticMesh','012A3998'),('00b84190','CEngineClothSimulationAnimatedMesh','012A39C0'),('00b841e0','CEngineClothSimulation2DAnimatedMesh','012A39EC')):
    T(r,c,f'??_G{c}@@UAEPAXI@Z',SD,f'slot 0 of the class table 0x{tb}.')
