import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); from trial import *
S1['00df5c90']='??0CQ_TraderConflictEvilScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'; S1['0066ccc0']=next(n for n in OWN('0066ccc0') if n.startswith('??0CRegionMinimap@@')); S1['007d2260']=next(n for n in OWN('007d2260') if n.startswith('?erase@')); S1['004f932c']=next(n for n in OWN('004f932c') if n.startswith('??4?$vector@VCAttack'))
t=R('0066ccc0'); go('0066ccc0',cut(t,'struct IDirect3DSurface9;','// slot 0 (0x0041C9C0)\n};','struct IDirect3DTexture9;\n#define FABLE_RETAIL_CSURFACE\n#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY\n#include "engine/CSurface.h"'),'shared CSurface.h')
t=R('00a148d0'); go('00a148d0',t.replace('#include "engine/CAsyncLoadingMemoryPool.h"\n','#include "engine/CAsyncLoadingMemoryPool.h"\n\ninline CAsyncLoadingMemoryPool::~CAsyncLoadingMemoryPool()\n{\n}\n',1),'inline destructor as in the home')
i='#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CLEVELSCRIPTBASE\n#define FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_CTOR\n%s#include "fable_string.h"\n#include "engine/CQ_TraderConflictEvilScript.h"\n#include "engine/CGameScriptInterface.h"\nextern CGameScriptInterfaceBase* pDSTGame;\ninline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }\n'
b='''NScript::CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
'''
for s in ('','#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE\n'): go('00df5c90',i%s+b,'shared header, CTimer() inline '+s.strip()[-24:])
go('00436fb0','#include <new>\n#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32\n#include "engine/CEngineManager.h"\ntemplate CEngineManager& __fastcall CTBaseSingleton<CEngineManager>::Get();\n','shared header + inline ~CTBaseSingleton')
t=R('007d2260'); go('007d2260',cut(t,'class CShoveHaPennyRegionDef {','};\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CSHOVEHAPENNYREGIONDEF_ASSIGN_MEMBERS\n#include "engine/CShoveHaPennyRegionDef.h"\n'),'shared header, local STLport')
t=R('007d14b0'); print(t[-1500:])
t=R('004f932c')
t1=rep(t,('    allocator() { }\n};','    allocator() { }\n    void deallocate(T* p, unsigned int) { free(p); }\n};'),('public:\n    T* _M_start;                                         // +0x00','public:\n    ~_Vector_base() { if (_M_start != 0) _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start); }\n    T* _M_start;                                         // +0x00'),('~vector();   ','~vector() { }   '),('#include "fable_compiler.h"','#include "fable_compiler.h"\nextern "C" void __cdecl free(void* block);'))
go('004f932c',t1,'~vector / ~_Vector_base / deallocate as in the home')
