"""0x01375550 ConstantFPS, 0x013B8774 fade ratio, 0x0129CB44 NAVIGATOR_TYPE_FLYER, 0x0139A728 StaticMapLoadingPriority, 0x013B8A04 PMeshBank, 0x013BC870 CThreadedFile::Manager, 0x013BD804 CCharString::NullString"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
R='006d8580 0057cb7e 0075aec0 00434f60 00663c40 00665860 0070d940 00912700 00b6dc40 00be06b0 004bc4f0 004bd160 004be3e0 004c0560 00401b80 0098ec40 0098ec70 0098ec90 0098f350 00991450 007791f0 00779260 007792d0'.split()
fresh(*R)
def sub(a,*S):
    t,n=rd(path(a))
    for x,y in S:
        t,k=re.subn(x,y,t,flags=re.M); assert k,(a,x)
    wr(path(a),t,n)
M='#define FABLE_RETAIL_CMAINGAMECOMPONENT\n#include "engine/CMainGameComponent.h"        // GetConstantFPS() reads ConstantFPS 0x01375550\n'
for a,g in (('006d8580','g_FramesPerSecond'),('0057cb7e','g_framesPerSecond'),('0075aec0','g_framesPerSecond')):
    sub(a,(r'^extern long %s;.*\n'%g,M),(r'\b%s\b'%g,'CMainGameComponent::GetConstantFPS()'))
D='#define FABLE_RETAIL_CDISPLAYENGINE_FADERANGERATIO\n#include "engine/CDisplayEngine.h"              // GetGamePrimitiveDefaultFadeRangeRatio() reads 0x013B8774\n'
sub('00434f60',(r'^extern float g_primitiveDrawDistanceScale;.*\n',''),(r'\bg_primitiveDrawDistanceScale\b','GamePrimitiveDefaultFadeRangeRatio'),(r'^#include "engine/CDisplayEngine.h"\n','#define FABLE_RETAIL_CDISPLAYENGINE_FADERANGERATIO\n#include "engine/CDisplayEngine.h"\n'))
for a in ('00663c40','00665860','0070d940'): sub(a,(r'^extern float g_primitiveDrawDistanceScale;.*\n',D),(r'\bg_primitiveDrawDistanceScale\b','CDisplayEngine::GetGamePrimitiveDefaultFadeRangeRatio()'))
for a in ('00665860','00912700'): sub(a,(r'^extern unsigned long FlyingNavigatorType;.*\n','extern const unsigned long NAVIGATOR_TYPE_FLYER;   // 0x0129CB44\n'),(r'\bFlyingNavigatorType\b','NAVIGATOR_TYPE_FLYER'))
for a in ('00b6dc40','00be06b0'): sub(a,(r'^extern EThreadedFilePriority g_HighLoadingPriority;.*\n','extern long StaticMapLoadingPriority;                 // 0x0139A728\n'),(r'\bg_HighLoadingPriority\b','(EThreadedFilePriority)StaticMapLoadingPriority'))
for a in ('004bc4f0','004bd160'):
    sub(a,(r'^extern CMeshDataBank\* g_pMeshDataBank;.*\n',''),(r'\bg_pMeshDataBank\b','PMeshBank'))
    t,n=rd(path(a)); t,k=re.subn(r'^(class CTCGraphicAppearance \{ ?)(\n?)(public:\n)',r'\1\nprotected:\n    static CMeshDataBank* PMeshBank;                        // 0x013B8A04\n\3',t,flags=re.M); assert k==1; wr(path(a),t,n)
for a in ('004be3e0','004c0560'): sub(a,(r'^extern CMeshDataBank\* g_pMeshDataBank;.*\n',''),(r'\bg_pMeshDataBank\b','PMeshBank'),(r'^#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"\n','#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_BANKS      // PMeshBank 0x013B8A04\n#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"\n'))
G=r'\bg_ThreadedFileManager\b'; ST='private:\n    static CThreadedFileManager Manager;           // 0x013BC870\npublic:\n'
for a in ('0098ec40','0098ec70','0098ec90','0098f350','00991450'):
    sub(a,(r'^extern CThreadedFileManager g_ThreadedFileManager;.*\n',''),(G,'Manager'))
    t,n=rd(path(a)); t,k=re.subn(r'^(class CThreadedFile( : public CBaseClassNonCopyable)?\s*\{)( public:.*\n|\npublic:\n)',lambda m:m[1]+'\n'+ST.rstrip('\n')+(' '+m[3].strip()[7:].strip() if m[3].strip()!='public:' else '')+'\n',t,flags=re.M); assert k==1,(a,k); wr(path(a),t,n)
for a in ('007791f0','00779260','007792d0'): sub(a,(r'^#define FABLE_RETAIL_CCHARSTRING\n','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CCHARSTRING_NULLSTRING      // 0x013BD804\n'),(r'^extern CCharString g_EmptyName;.*\n',''),(r'\bg_EmptyName\b','CCharString::NullString'))
# 00401b80 threaded file
sub('00401b80',(r'^extern CThreadedFileManager g_ThreadedFileManager;.*\n','#define FABLE_RETAIL_CTHREADEDFILE\n#define FABLE_RETAIL_CTHREADEDFILE_GETMANAGER            // CThreadedFile::Manager 0x013BC870\n#include "fable_threaded_file.h"\n'),(r'\bg_ThreadedFileManager\.','CThreadedFile::GetManager()->'))
fresh('006d8580','0057cb7e','0075aec0')   # ConstantFPS: the accessor moves the load; left for a later kit
