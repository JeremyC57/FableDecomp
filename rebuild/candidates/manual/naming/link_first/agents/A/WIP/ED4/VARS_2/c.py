"""0x013D2838 CASuspendableProcess::PActiveProcess, 0x013D2880 GEnableSIMD, 0x0126DEAC CTCDrunkenness"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
R='006e71b0 006e7410 008902e0 00898c40 0089b5b0 00cbf6dc 00a44660 00a9d480 00bb1f50 007ed2c0'.split(); fresh(*R)
def sub(a,*S):
    t,n=rd(path(a))
    for x,y in S:
        t,k=re.subn(x,y,t,flags=re.M); assert k,(a,x)
    wr(path(a),t,n)
P='#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27   // GetPActiveProcess() reads PActiveProcess 0x013D2838\n'
G=r'\bg_pScriptRunner\b(?! 0x)'
for a in ('006e71b0','006e7410','00898c40','0089b5b0','00cbf6dc'):
    sub(a,(r'^extern CSuspendableProcessMicrothread\* g_pScriptRunner;.*\n',''),(r'^#include "engine/CSuspendableProcessMicrothread.h"',P+'#include "engine/CSuspendableProcessMicrothread.h"'))
    t,n=rd(path(a)); t=re.sub(r'^(?!//)(.*)$',lambda m:m[1].replace('g_pScriptRunner->StopRunning','CASuspendableProcess::GetPActiveProcess()->IsSuspendableProcessStopping()').replace('g_pScriptRunner','CASuspendableProcess::GetPActiveProcess()'),t,flags=re.M); t=re.sub(r'the established \?g_pScriptRunner@@3PAVCSuspendableProcessMicrothread@@A','CASuspendableProcess::PActiveProcess (Ego_r.pdb / FableWin.pdb)',t).replace('g_pScriptRunner','PActiveProcess'); wr(path(a),t,n)
sub('008902e0',(r'^class CSuspendableProcessMicrothread;\nextern CSuspendableProcessMicrothread\* g_pScriptRunner;.*\n',P+'#include "engine/CSuspendableProcessMicrothread.h"\n'),(r'&& g_pScriptRunner\)','&& CASuspendableProcess::GetPActiveProcess())'))
sub('00a44660',(r'^extern CSuspendableProcessMicrothread\* g_pScriptRunner;.*\n',''),(r'\bg_pScriptRunner = ','PActiveProcess = '),(r'^(class CASuspendableProcess \{\n)',r'\1protected:\n    static CASuspendableProcess* PActiveProcess;     // 0x013D2838\n'))
sub('00a9d480',(r'^#include "engine/CMatrix4x4.h"\n','#define FABLE_RETAIL_CMATRIX4X4_SIMD_ORIGINAL_FLAG    // GEnableSIMD 0x013D2880\n#include "engine/CMatrix4x4.h"\n'))
sub('00bb1f50',(r'^#include "engine/NVectorMath.h"\n','#define FABLE_RETAIL_VECTOR_NORMALISE_PASS29          // GEnableSIMD 0x013D2880\n#include "engine/NVectorMath.h"\n'),(r'\bg_SSEAvailable\b','GEnableSIMD'))
