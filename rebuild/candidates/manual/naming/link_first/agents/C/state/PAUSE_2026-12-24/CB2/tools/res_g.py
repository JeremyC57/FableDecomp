"""RES group: the ??_G copies of the constructor rows get retail's text (visible destructors, class operator delete)"""
import glob
def ed(a,*R):
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(f,newline='').read(); c='\r\n' in t; t=t.replace('\r\n','\n')
    for o,n in R:
        assert t.count(o)==1,(a,t.count(o),o); t=t.replace(o,n)
    open(f,'w',newline='').write(t.replace('\n','\r\n') if c else t)
MM='''#include "fable_compiler.h"
class CEngineLandscapeMemoryManager { public:
    void FreeVirtual(void* block);                 // 0x00BD9B90
};
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0
'''
OD='    static void operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }\n'
ed('00ae0600',('    virtual ~CParticleSimulation();\n','    virtual ~CParticleSimulation() { Clear(); }             // visible, as the deleting destructor 0x00AE6070 has it expanded\n'))
ed('00ae3550',('''struct CCountedPointer_RenderData {                    // CCountedPointer<CParticleSimulationRenderData>
    void* Object;
    void* Info;
    CCountedPointer_RenderData() : Object(0), Info(0) {}
};
''','''#include "engine/CCountedPointer.h"
class CParticleSimulationRenderData;
'''),('    CCountedPointer_RenderData  RenderData; ','    CCountedPointer<CParticleSimulationRenderData> RenderData; '),
 ('    virtual ~CParticleSimulation();\n','    virtual ~CParticleSimulation() { Clear(); }        // visible, as the deleting destructor 0x00AE6070 has it expanded\n'))
ed('00af19a0',('''struct SEmitterBuffers {                    // four raw pointers, nulled by the inline constructor
    void* m_pEmitters;                      // +0x00
    void* m_pParticles;                     // +0x04
    void* m_pTextures;                      // +0x08
    void* m_pOwner;                         // +0x0c
    SEmitterBuffers() : m_pEmitters(0), m_pParticles(0), m_pTextures(0), m_pOwner(0) { }
};
''','''#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY   // 0x00AF1BD0 calls both pointer destructors
#include "engine/CCountedPointer.h"
class CBankFileAsyncData;
'''),('namespace NParticleEngine {\nclass CParticleEmitterInfo','namespace NParticleEngine {\nclass CParticleEmitter;\nclass CParticleEmitterInfo'),
 ('        SEmitterBuffers m_buffers;          // +0x1c\n        unsigned long   m_size;             // +0x2c\n','        CCountedPointer<CBankFileAsyncData> FileData;   // +0x1c\n        CCountedPointer<CParticleEmitter>   PEmitter;   // +0x24\n        unsigned long   m_size;             // +0x2c\n'),
 ('    , m_buffers()\n',''))
ed('00bddda0',('class CEngineMap;\n',MM+'class CEngineMap;\n'),('    virtual ~CObjectTypeCollection();\n','    virtual ~CObjectTypeCollection();\n    '+OD))
f=glob.glob('rebuild/src/compiled/*/*/*_00bf3a10.cpp')[0]
ed('00bf3a10',('class CMovableResource {\npublic:\n',MM+'class CMovableResource {\npublic:\n'),('    virtual ~CEngineLandscapePatch();\n','    void Clear();                                  // 0x00BF38F0\n    FABLE_FORCEINLINE virtual ~CEngineLandscapePatch() { Clear(); }   // visible: the deleting destructor 0x00BF5D30 has it expanded\n'+OD))
ed('00bf3a40',('class CMovableResource { public:',MM+'class CMovableResource { public:'),('    virtual ~CEngineLandscapePatch();\n','    virtual ~CEngineLandscapePatch();\n'+OD))
f='rebuild/include/engine/CLandscapeBackgroundSubNodeBase.h'; t=open(f,newline='').read(); o='''public:
    virtual ~CLandscapeBackgroundSubNodeBase(); '''; i=t.index(o); j=t.index('\n',i+8+len(o)-10)
j=t.index('\n',i+len('public:\n')); line=t[i+8:j+1]
t=t[:i]+'public:\n#ifndef FABLE_RETAIL_CLANDSCAPEBACKGROUNDSUBNODEBASE_IMPLICIT_DTOR   // implicit in retail: 0x00BE8D90 and 0x00BF8D10 store the root vftable themselves\n'+line+'#endif\n'+t[j+1:]
open(f,'w',newline='').write(t)
ed('00bf8c80',('    CLandscapeBackgroundTreeNode(CEngineLandscapeMap* map,','    ~CLandscapeBackgroundTreeNode();               // 0x00BF73A0\n    CLandscapeBackgroundTreeNode(CEngineLandscapeMap* map,'),
 ('#define FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODEBASE\n',MM+'#define FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODEBASE\n#define FABLE_RETAIL_CLANDSCAPEBACKGROUNDSUBNODEBASE_IMPLICIT_DTOR\n'),
 ('    virtual bool IsPatch();\n','    virtual bool IsPatch();\n'+OD))
ed('00bde860',('    virtual ~CMovableResource();\n','    virtual ~CMovableResource() { }                          // visible: the deleting destructor 0x009D5110 has it expanded\n'),
 ('        static void operator delete(void* p, CMovableResource* owner);\n','        static void operator delete(void* p, CMovableResource* owner);\n        static void operator delete(void* p) { g_pEngineGlobals_01436ea8->LocalDetailPool->FreeVirtual(p); }\n'),
 ('    void* Allocate(unsigned int size, CMovableResource* owner);   // 0x00BD9AF0\n','    void* Allocate(unsigned int size, CMovableResource* owner);   // 0x00BD9AF0\n    void FreeVirtual(void* block);                           // 0x00BD9B90\n'))
