import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('004336bc')
cut('004336bc','class CWideString {\npublic:\n    unsigned short*','namespace NBankFileManager','''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CUIDEF_ALLOC
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "engine/NUISystem_CUIDef.h"                   // NUISystem::CUIDef::Alloc 0x00433670
''')
cut('004336bc','class CCharString {\npublic:\n    void*','class CDefinitionManager;','')
ed('004336bc',('SDefinitionType("UI", CreateUIDef)','SDefinitionType("UI", reinterpret_cast<void * (__cdecl *)()>(&NUISystem::CUIDef::Alloc))'))
t,n=rd(path('004336bc')); t=re.sub(r'void\* CreateUIDef\(\);.*\n','',t); wr(path('004336bc'),t,n)
