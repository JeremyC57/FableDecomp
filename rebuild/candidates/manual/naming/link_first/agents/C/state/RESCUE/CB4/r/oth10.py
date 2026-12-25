exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
p=K+'hdr/CEngineSceneEnumerator.h'; h=open(p).read()
if '_CTOR_DECL' not in h:
    a='    virtual void ProcessPrimitive(CEngineInternalPrimitiveBase&) = 0;'; assert h.count(a)==1
    h=h.replace(a,'#ifdef FABLE_RETAIL_CENGINESCENEENUMERATOR_CTOR_DECL   // row 0x00B31D80 alone: the constructor is compiler-made in the PDBs\n    CEngineSceneEnumerator();\n#endif\n'+a); open(p,'w').write(h)
put('00b31d80','??0CEngineSceneEnumerator@@QAE@XZ','''#define FABLE_RETAIL_VT_CENGINESCENEENUMERATOR
#define FABLE_RETAIL_CENGINESCENEENUMERATOR_CTOR_DECL
#include "engine/CEngineSceneEnumerator.h"

CEngineSceneEnumerator::CEngineSceneEnumerator()
{
}
''')
H='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA
#include "engine/CPhysicsMeshInfo.h"

'''
i=open('rebuild/src/compiled/00/a2/CPhysicsMeshInfoCMeshData_IsResourceLoaded_00a23ff0.cpp').read(); print(i[:3000])
