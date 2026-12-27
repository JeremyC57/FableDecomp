import glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PSCTAB_1/'
D='#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER\n#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY\n#define FABLE_RETAIL_CARRAY\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL\n'
I='#include "engine/NParticleEngine_CParticleDataBank.h"\n\nnamespace NParticleEngine {\n\n'
B={'00af1600':('CParticleDataBank::~CParticleDataBank()\n{\n}\n',''),
'00af1670':('CParticleDataBank::CParticleDataBank()\n{\n    GetResourceList().SetResourceUnloadDelay(0);\n    GetResourceList().SetMaximumMemory(0x10000);\n}\n','#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33\n#define FABLE_RETAIL_CRESOURCELIST\n#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD\n#define FABLE_RETAIL_CRESOURCE_SET_MAXIMUM_PASS33\n#define FABLE_RETAIL_CRESOURCELIST_SETRESOURCEUNLOADDELAY\n'),
'00af15b0':('void CParticleDataBank::Close()\n{\n    ParticleEmitters.clear();\n    CBankFile::Close();\n}\n',''),
'00af11e0':('unsigned long CParticleDataBank::GetDataFormatVersion()\n{\n    return 111;\n}\n',''),
'00af11f0':('bool CParticleDataBank::IsDiskFile(unsigned long, unsigned long)\n{\n    return false;\n}\n',''),
'00af1200':('void CParticleDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, unsigned long, CDataOutputStream&, CDataOutputStream&)\n{\n}\n',''),
'00af1280':('CParticleEmitterInfo* CParticleDataBank::GetParticleEmitterInfo(unsigned long index)\n{\n    return &ParticleEmitters[index];\n}\n',''),
'00af16e0':('void CParticleDataBank::NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>&)\n{\n    ParticleEmitters.resize(size);\n    for (unsigned long i = 0; i < size; ++i) {\n        CParticleEmitterInfo& info = ParticleEmitters[i];\n        info.Index = i;\n        info.Bank = this;\n    }\n}\n','')}
for a,(b,d) in B.items():
    h=[]
    for l in open(glob.glob(S+'wt_coord/rebuild/src/compiled/00/af/*_%s.cpp'%a)[0]).read().split('\n'):
        if l.startswith('//'): h.append(l)
        elif l.startswith('#include "rebuild_abi'): continue
        else: break
    open(R+'e/%s.cpp'%a,'w').write('\n'.join(h)+'\n'+D+d+I+b+'}\n')
