# heads.py : the comment lines of the 17 rows (exec'd by mk.py; HD[address])
X={
'00aba980':('C3DMeshFileSubMeshChunk::FindFirstPrimitive() const -- the first "PRIM" child as a counted pointer, null when there is none','?FindFirstPrimitive@C3DMeshFileSubMeshChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFilePrimitiveChunk@@@@XZ',160,164),
'00abaa10':('C3DMeshFileSubMeshChunk::FindNextPrimitive(previous) const -- the next child of the same type after `previous`, null after the last','?FindNextPrimitive@C3DMeshFileSubMeshChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFilePrimitiveChunk@@@@ABV2@@Z',170,174),
'00abc080':('C3DMeshFileSubMeshChunk::CountVertices() const -- the vertices of all primitives together','?CountVertices@C3DMeshFileSubMeshChunk@@QBEKXZ',220,229),
'00abc1b0':('C3DMeshFileSubMeshChunk::CountTriangles() const -- the triangles of every "TRIS" child of all primitives together','?CountTriangles@C3DMeshFileSubMeshChunk@@QBEKXZ',235,249),
'00abafe0':('C3DMeshFilePrimitiveChunk::PeekVertices() const -- the "VERT" child as a counted pointer, null when there is none','?PeekVertices@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileVerticesChunk@@@@XZ',697,702),
'00abb300':('C3DMeshFilePrimitiveChunk::FindFirstTriangles() const -- the first "TRIS" child as a counted pointer, null when there is none','?FindFirstTriangles@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileTrianglesChunk@@@@XZ',750,754),
'00abb390':('C3DMeshFilePrimitiveChunk::FindNextTriangles(previous) const -- the next child of the same type after `previous`, null after the last','?FindNextTriangles@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileTrianglesChunk@@@@ABV2@@Z',760,764),
'00aba360':('C3DMeshFileVerticesChunk::GetCount() const -- the number of vertices in VertexList (+0x10, 32 bytes each)','?GetCount@C3DMeshFileVerticesChunk@@QBEKXZ',1004,1006),
'00aba370':('C3DMeshFileTrianglesChunk::GetCount() const -- the number of triangles in TriangleList (+0x2C, 6 bytes each)','?GetCount@C3DMeshFileTrianglesChunk@@QBEKXZ',1125,1127),
'00ac1020':('C3DMeshFileMaterialChunk::GetMap(type) -- the first map of the material with this map type, null when there is none','?GetMap@C3DMeshFileMaterialChunk@@QAE?AV?$CCountedPointer@VC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z',243,254),
'00ac1160':('C3DMeshFileMaterialChunk::GetMap(type) const -- the first map of the material with this map type, null when there is none','?GetMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@W4EMaterialMapType@@@Z',260,271),
'00ac0ce0':('C3DMeshFileMaterialChunk::FindFirstMap() -- the first "MMAP" child as a counted pointer, null when there is none','?FindFirstMap@C3DMeshFileMaterialChunk@@QAE?AV?$CCountedPointer@VC3DMeshFileMapChunk@@@@XZ',287,291),
'00ac0d70':('C3DMeshFileMaterialChunk::FindNextMap(previous) -- the next child of the same type after `previous`, null after the last','?FindNextMap@C3DMeshFileMaterialChunk@@QAE?AV?$CCountedPointer@VC3DMeshFileMapChunk@@@@ABV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@@Z',297,301),
'00ac0e50':('C3DMeshFileMaterialChunk::FindFirstMap() const -- the first "MMAP" child as a counted pointer, null when there is none','?FindFirstMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@XZ',307,311),
'00ac0ee0':('C3DMeshFileMaterialChunk::FindNextMap(previous) const -- the next child of the same type after `previous`, null after the last','?FindNextMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@ABV2@@Z',317,321),
'00a99610':('C3DAnimFileRootChunk::GetNonLoopingDuration() const -- (matrices - 1) / samples per second of the first sequence of the first object','?GetNonLoopingDuration@C3DAnimFileRootChunk@@QBEMXZ',210,217),
'00a99110':('C3DAnimFileRootChunk::FindFirstObject() const -- the first "AOBJ" child as a counted pointer, null when there is none','?FindFirstObject@C3DAnimFileRootChunk@@QBE?AV?$CCountedPointer@$$CBVC3DAnimFileObjectChunk@@@@XZ',259,263)}
U={'00ab':('lib_3d_mesh_file_submesh.cpp','00aba980'),'00ac':('lib_3d_mesh_file_material.cpp','00ac0ce0'),'00a9':('lib_3d_anim_file.cpp','00a99110')}
W_={'00ab':'''// The finders stand in the same file as the two counting functions, so these call them; GetCount of the vertices and of the triangles
// stands below them and is expanded in both.
''','00ac':'''// The four finders stand below both GetMap functions, which call them.
''','00a9':'''// FindFirstObject stands below GetNonLoopingDuration, which calls it. The first object and its first sequence are not tested for null,
// as in Fable.exe (0x00A99620): a file without them stops there.
'''}
HD={}
for a,(d,s,x,y) in X.items():
    f,p=U[a[:4]]; h='// %s\n// Leaf: %s\n// Retail: Fable.exe @ 0x%s; %s lines %d to %d (FableWin.pdb).\n'%(d,s,a.upper(),f,x,y)
    if a==p: h+='// This file holds %d functions of %s in the order of their source lines:\n'%(sum(q[:4]==a[:4] for q in X),f)+''.join('//   0x%s lines %d to %d %s\n'%(q.upper(),v[2],v[3],v[0].split(' -- ')[0]) for q,v in sorted(X.items(),key=lambda i:i[1][2]) if q[:4]==a[:4])+W_[a[:4]]
    HD[a]=h
