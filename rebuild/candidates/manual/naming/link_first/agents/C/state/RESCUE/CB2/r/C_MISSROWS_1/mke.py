import os,re,subprocess
S=os.environ['S']; K=os.environ['L']+'/r/C_MISSROWS_1/'; W=S+'/wt_cb2_h/'
ls=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n')
path={a:next(x for x in ls if x.endswith('_%s.cpp'%a)) for a in '00a4c1c0 00a5c570 0067f790 0067fdb0 0067fdd0 00761bd0 00af15b0'.split()}
b=open(K+'mkb.py').read()
leaf={a:[l.split()[2] for l in open(K+'b/%s.cpp'%a) if l.startswith('//@T')][0] for a in (f[:-4] for f in os.listdir(K+'b'))}
R=[ # address, length, file name, parent, module, name, head, body lines
('00a4c1d0',8,'C3DAnimation2_SetAllocationCapacity','00a4c1c0','C3DAnimation2','SetAllocationCapacity','C3DAnimation2::SetAllocationCapacity(unsigned long) -- set the capacity of the memory pool that the animation takes its memory from',
 ['The file of 0x00A4C1C0 holds the code: retail has the two functions behind it in the same source file.','Name: stands in all three PDBs; public; lib_3d_animation_2.cpp 908-910 in FableWin.pdb. Callee: CSimpleMemoryPool::SetCapacity 0x00A5C5C0, by a jump.']),
('00a4c1e0',8,'C3DAnimation2_GetAllocationSize','00a4c1c0','C3DAnimation2','GetAllocationSize','C3DAnimation2::GetAllocationSize() const -- how many bytes the memory pool of the animation has handed out',
 ['The file of 0x00A4C1C0 holds the code: retail has the two functions behind it in the same source file.','Name: stands in all three PDBs; public; lib_3d_animation_2.cpp 916-918 in FableWin.pdb. Callee: CSimpleMemoryPool::CalculateMemoryAllocatedByClient 0x00A5C850, by a jump.']),
('00a5c6b0',40,'CSimpleMemoryPoolCMemoryBlock_CMemoryBlock','00a5c570','CSimpleMemoryPool::CMemoryBlock','CMemoryBlock','CSimpleMemoryPool::CMemoryBlock::CMemoryBlock(unsigned char*, unsigned long) -- a block over memory that belongs to somebody else',
 ['The file of 0x00A5C570 holds the code: retail has all functions of the pool in one source file.','Name: stands in all three PDBs; public; lib_simple_memory_pool.cpp 225-228 in FableWin.pdb. SetMemoryPool 0x00A5C7E0 has it expanded.']),
('00a5c700',30,'CSimpleMemoryPool_Free','00a5c570','CSimpleMemoryPool','Free','CSimpleMemoryPool::Free(void*) -- give an area back to the pool',
 ['The file of 0x00A5C570 holds the code: retail has all functions of the pool in one source file.','Name: stands in all three PDBs; public; lib_simple_memory_pool.cpp 64-73 in FableWin.pdb.'])]
for a,n,c,par in (('0067f590',9,'CPhysicalPrimitiveBase','0067f790'),('0067f5a0',9,'CPhysicalPrimitiveMesh','0067f790'),('0067f6d0',16,'CPhysicalPrimitiveSphere','0067fdb0'),('0067f730',16,'CPhysicalPrimitiveCylinder','0067fdd0')):
    R.append((a,n,'NHitLocations%s_%s'%(c,c),par,'NHitLocations::'+c,c,'NHitLocations::%s::%s() -- '%(c,c)+('only the class table is stored' if n==9 else 'the class table is stored, `BaseName` is the empty name (index -1); the sizes are not set'),
     ['The compiler makes this constructor where it is used; the object of the row 0x%s writes it.'%par.upper(),'Name: stands in FableWin.pdb and Ego_d.pdb, without source lines, as a function made by the compiler has them. '+('CPhysicalPrimitiveMesh::Alloc 0x0067F790 has it expanded, as part of the derived constructor.' if c.endswith('Base') else 'The class\'s Alloc 0x%s has it expanded.'%par.upper())]))
R+=[('00761b90',59,'NShapeCSubdivisionTriangle_CSubdivisionTriangle','00761bd0','NShape::CSubdivisionTriangle','CSubdivisionTriangle','NShape::CSubdivisionTriangle::CSubdivisionTriangle(owner, points) -- a closed shape over these points; then its up direction is worked out',
 ['The object of the row 0x00761BD0, the class\'s destructor, writes it.','Name: stands in all three PDBs; public; tc_geometric_shapes.cpp 887-890 in FableWin.pdb, the destructor behind it (894-896).','UpdateSubdivisions 0x007634E0 has it expanded; so the body stays in engine/NShape_CSubdivisionTriangle.h and this is a pick-any copy.',
  'Callees: the copy constructor of vector<C3DVector> 0x006F0810, GetUpDirection 0x00760A70.']),
('00af1d70',20,'std_copyptrs','','std','__copy_ptrs','std::__copy_ptrs(first, last, result, __false_type), of CParticleEmitterInfo -- copy records whose assignment is not a plain copy of bytes: the counted loop std::__copy does it',
 ['Name: STLport 4.6 stl/_algobase.h; no PDB has it, because the PDBs are of programs with another STL library.','Callee: std::__copy 0x00AF1CE0.']),
('00af1e50',57,'stdvectorCParticleEmitterInfo_erase','00af15b0','std::vector<NParticleEngine::CParticleEmitterInfo>','erase','std::vector<NParticleEngine::CParticleEmitterInfo>::erase(first, last) -- move the records behind the range down and destroy the ones left over',
 ['The object of the row 0x00AF15B0 writes it, whose clear() is erase(begin(), end()).','Name: STLport 4.6 stl/_vector.h. FableWin.pdb and Ego_d.pdb have erase of this vector with iterator classes in its signature, because they are of programs with another STL library; STLport\'s iterator is a pointer.','Callees: std::__copy 0x00AF1CE0, std::__destroy_aux 0x00AF1D90.']),
('00af1fd0',49,'stdvectorCParticleEmitterInfo_clear','00af15b0','std::vector<NParticleEngine::CParticleEmitterInfo>','clear','std::vector<NParticleEngine::CParticleEmitterInfo>::clear() -- destroy all records and keep the memory',
 ['The object of the row 0x00AF15B0, CParticleDataBank::Close, writes it and has it expanded.','Name: stands in FableWin.pdb and Ego_d.pdb; public. The body is STLport 4.6 stl/_vector.h.','Callees: std::__copy 0x00AF1CE0, std::__destroy_aux 0x00AF1D90 (clear() is erase(begin(), end())).'])]
rows=[]
for a,n,f,par,mod,name,head,lines in R:
    t='// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes; nothing in Fable.exe refers to it.\n'%(head,leaf[a],a.upper(),n)+''.join('// %s\n'%x for x in lines)
    if par: t+='#include "../src/compiled/%s"\n'%path[par].split('compiled/')[1]
    else: t+=open(K+'body_00af1d70.cpp').read()
    open(K+'n/%s.cpp'%a,'w').write(t); rows.append('\t'.join([a,str(n),'%s/%s/%s_%s'%(a[:2],a[2:4],f,a),par,mod,name,leaf[a]]))
open(K+'newrows.tsv','w').write('\n'.join(rows)+'\n')
