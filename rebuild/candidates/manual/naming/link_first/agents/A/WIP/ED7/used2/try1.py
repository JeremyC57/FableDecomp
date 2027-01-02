import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); from trial import *
t=R('0066ccc0'); go('0066ccc0',cut(t,'struct IDirect3DSurface9;','// slot 0 (0x0041C9C0)\n};','#define FABLE_RETAIL_CSURFACE\n#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY\n#include "engine/CSurface.h"') if '// slot 0 (0x0041C9C0)\n};' in t else t,'shared CSurface.h')
t=R('00a148d0'); go('00a148d0',t.replace('CAsyncLoadingMemoryPool::CAsyncLoadingMemoryPool()','inline CAsyncLoadingMemoryPool::~CAsyncLoadingMemoryPool()\n{\n}\nCAsyncLoadingMemoryPool::CAsyncLoadingMemoryPool()',1) if t.count('\nCAsyncLoadingMemoryPool::CAsyncLoadingMemoryPool()') else t,'inline destructor')
i='#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CLEVELSCRIPTBASE\n#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE\n#define FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_CTOR\n#include "fable_string.h"\n#include "engine/CQ_TraderConflictEvilScript.h"\n#include "engine/CGameScriptInterface.h"\nextern CGameScriptInterfaceBase* pDSTGame;\n'
go('00df5c90',i+'''NScript::CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
''','shared header')
go('00436fb0','#include <new>\n#include "engine/CEngineManager.h"\ntemplate CEngineManager& __fastcall CTBaseSingleton<CEngineManager>::Get();\n','shared header')
t=R('00b67ec0'); go('00b67ec0',rep(t,('T* newStart = (T*)malloc(len * sizeof(T));','T* newStart = len != 0 ? (T*)malloc(len * sizeof(T)) : 0;'),('    free(_M_start);','    if (_M_start != 0)\n        free(_M_start);')),'checks of 0 in place')
