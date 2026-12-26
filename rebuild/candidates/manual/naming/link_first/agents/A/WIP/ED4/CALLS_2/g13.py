"""E4_CALLS_2, part 13: 0x00AE89E0 calls 0x00AF1480 by its landed name (CCountedPointer<CParticleEmitter> from the shared header)"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
t,n=rd(path('00ae89e0'))
def one(a,b):
    global t; assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
i=t.index('struct SCountBlock;\n'); j=t.index('struct CParticleEmitterInfo {')
t=t[:i]+'typedef CCountedPointer<CEmitter> CEmitterPointer;                       // destructor 0x00AE94A0\nnamespace NParticleEngine {\n'+t[j:]
one('struct CParticleEmitterInfo {','class CParticleEmitterInfo { public:'); one('// 0x00AF1480\n};\nnamespace NParticleEngine {\n','// 0x00AF1480\n};\n')
one('    SCountBlock* Block;\n','    void* Block;\n'); one('            CParticleEmitterInfo* info','            NParticleEngine::CParticleEmitterInfo* info'); t=t.replace('emitter.Object','emitter.Data').replace('it->second.Object','it->second.Data')
one('namespace NParticleEngine { class CParticleEmitter; }\n','#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY\n#include "engine/CCountedPointer.h"\nnamespace NParticleEngine { class CParticleEmitter; }\n')
wr(path('00ae89e0'),t,n)
one('class CParticleDataBank { public:\n    CParticleEmitterInfo* GetEmitterInfo','class CParticleDataBank { public:\n    struct ::CParticleEmitterInfo* GetEmitterInfo')
one('// 0x00AF1280\n','// 0x00AF1280 (return type as its other caller 0x00AE8A80 binds it)\n')
one('* info = EmitterBank->GetEmitterInfo(handle)','* info = (NParticleEngine::CParticleEmitterInfo*)EmitterBank->GetEmitterInfo(handle)')
one('namespace NParticleEngine { class CParticleEmitter; }\n','struct CParticleEmitterInfo;\nnamespace NParticleEngine { class CParticleEmitter; }\n')
wr(path('00ae89e0'),t,n)
