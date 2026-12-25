exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
i=open('rebuild/src/compiled/00/a2/CPhysicsMeshInfoCMeshData_IsResourceLoaded_00a23ff0.cpp').read(); inc=i[i.index('// The option set of'):i.index('bool CPhysicsMeshInfo')].replace('#define FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA\n','#define FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA\n#define FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_ACCESS\n')
h=open('rebuild/include/engine/CPhysicsMeshInfo.h').read(); a='    class CMeshData;\n'; assert h.count(a)==1
open(K+'hdr/CPhysicsMeshInfo.h','w').write(h.replace(a,'#ifdef FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_ACCESS   // opt-in (row 0x00A2B630): its emission helper names the private class\npublic:\n#endif\n'+a))
b=open('rebuild/src/compiled/00/a2/CPhysicsMeshInfoCMeshData_CMeshData_00a2b630.cpp').read(); c=[l for l in b[:b.index('#include')].split('\n') if l.startswith('//')]
k=[n for n,l in enumerate(c) if l.startswith('// Layout: engine/CResource.h')][0]; c=c[:k]+['// Unit: also the constructor 0x00A2AA80 (a thin row of this file), which stores the class table; class from engine/CPhysicsMeshInfo.h.']
t='\n'.join(c).replace('The private PDB ctor (body not reconstructed) emits the vtable; DestroyOne','DestroyOne')
open(K+'src/00a2b630.cpp','w').write(t+'\n'+inc+'''CPhysicsMeshInfo::CMeshData::CMeshData(const CPhysicsMeshInfo* owner)   // 0x00A2AA80
{
    Owner = const_cast<CPhysicsMeshInfo*>(owner);
}

// Emission harness (not retail code, not graded): destroying the object by name makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CPhysicsMeshInfo::CMeshData* data)
{
    data->CPhysicsMeshInfo::CMeshData::~CMeshData();
}
''')
open(K+'src/00a2aa80.cpp','w').write('''// CPhysicsMeshInfo::CMeshData::CMeshData(const CPhysicsMeshInfo* owner) -- base CResource(), class table 0x0129CD78, FileData and Mesh empty, Owner
// Leaf: ??0CMeshData@CPhysicsMeshInfo@@QAE@PBV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2AA80, length 36 bytes.
// Evidence: FableWin.pdb 0x031418B0 (one PDB has the function name); the type records of Ego_r.pdb have the same constructor, FileData, Mesh and Owner.
// Callees: CResource::CResource @ 0x009FBEC0.
// Thin row: the function stands in the unit of 0x00A2B630; no code of its own here.
#include "../src/compiled/00/a2/CPhysicsMeshInfoCMeshData_CMeshData_00a2b630.cpp"
''')
