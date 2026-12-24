import glob,re
s=open(glob.glob('rebuild/src/compiled/*/*/*_00bcfcb0.cpp')[0],newline='').read()
f=glob.glob('rebuild/src/compiled/*/*/*_00bcfde0.cpp')[0]
body=s[s.index('#include "engine/CMatrix3x4.h"'):]
body=body.replace('#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"\n','').replace('#include "engine/CMatrix3x4.h"\n','')
body=body.replace('CEngineClothSimulationAnimatedMesh','CEngineClothSimulation2DAnimatedMesh').replace('//00B81ED0','//00B81F00')
body=body.replace('void CEngineInternalPrimitiveAnimatedMesh::Init','void CEngineInternalPrimitive2DAnimatedMesh::Init').replace('(Simulation(this),false,false)','(Simulation(this),true,true)')
t='''// CEngineInternalPrimitive2DAnimatedMesh::InitialiseSimulation(const C3DMeshInfo*,const C3DMesh2&) -- build cloth simulation once and register it
// Leaf: ?InitialiseSimulation@CEngineInternalPrimitive2DAnimatedMesh@@UAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCFDE0.
// Identity: slot 34 of CEngineInternalPrimitive2DAnimatedMesh's vftable 0x012A7A44, inherited by CEngineInternalPrimitive2DMorphedAnimatedMesh's; the spelling is in
//   Ego_r.pdb and FableWin.pdb. The mesh class is the shared header's; the simulation-info pointer at +0x64 is read through the row's SimulationInfoPointer
//   view and the other local models stay, as in the 3D twin 0x00BCFCB0.
// Native C3DPrimitive2 strideA0 vs donorAC (three arrays each shrink4); cloth array begins20 in both; primitive array count90/pointer94 vs donor98/9C.
// SimulationInfo is native20 vs donor24, cloth simulation180 vs184 (ParticleSims12 vs16).
// Callees: B81E00 info ctor, B81F00 animated cloth ctor (it takes the AnimatedMesh base), BA7CF0 counted pointer ctor, B82330 add, B817D0 register.
// BA7CF0 creates12-byte block(count0,destroy4,object8), destroyBA7990 is actual one-argument fastcall wrapper.
#include <stddef.h>
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#include "fable_compiler.h"
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
'''+body
open(f,'w',newline='').write(t)
