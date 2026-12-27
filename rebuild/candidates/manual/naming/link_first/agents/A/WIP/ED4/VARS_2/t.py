"""the two tests that link a changed row: symbol declarations only"""
import os,sys,glob,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def sub(a,*S):
    p=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]; t,n=rd(p)
    if 'CDisplayEngine::GamePrim' in t or 'CASuspendableProcess::PActive' in t: return
    for x,y in S:
        assert t.count(x)==1,(a,x,t.count(x)); t=t.replace(x,y)
    wr(p,t,n)
READS=(('d==(g_primitiveDrawDistanceScale+1)*24','d==(CDisplayEngine::GetGamePrimitiveDefaultFadeRangeRatio()+1)*24'),('g_primitiveDrawDistanceScale=0;assert','FadeRangeRatio::Set(0);assert'),('g_primitiveDrawDistanceScale=float(i%16);','FadeRangeRatio::Set(float(i%16));'))
sub('0070e2a0',('extern float g_primitiveDrawDistanceScale;                          // 0x013B8774\n','#define FABLE_RETAIL_CDISPLAYENGINE_FADERANGERATIO\n#include "engine/CDisplayEngine.h"                                  // GamePrimitiveDefaultFadeRangeRatio 0x013B8774\n'),
 ('\nfloat g_primitiveDrawDistanceScale;\n','\nfloat CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio;\nstruct FadeRangeRatio : CDisplayEngine {static void Set(float ratio){GamePrimitiveDefaultFadeRangeRatio=ratio;}};\n'),*READS)
sub('008902e0',('class CSuspendableProcessMicrothread {};\nCSuspendableProcessMicrothread* g_pScriptRunner;\n','class CASuspendableProcess {\npublic:\n    static void SetActive(CASuspendableProcess* process) { PActiveProcess=process; }\n    static bool HasActive() { return PActiveProcess!=0; }\nprotected:\n    static CASuspendableProcess* PActiveProcess;\n};\nCASuspendableProcess* CASuspendableProcess::PActiveProcess;\nclass CSuspendableProcessMicrothread : public CASuspendableProcess {};\n'),
 ('g_pScriptRunner=(i&4)?&task:0;','CASuspendableProcess::SetActive((i&4)?&task:0);'),('granted && g_pScriptRunner && !expectedQuiet','granted && CASuspendableProcess::HasActive() && !expectedQuiet'))
