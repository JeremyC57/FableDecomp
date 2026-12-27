"""E4_CALLS_2, part 1: variables"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def sub(a,*S):
    t,n=rd(path(a))
    for x,y in S:
        t,k=re.subn(x,y,t,flags=re.M); assert k,(a,x)
    wr(path(a),t,n)
if __name__=='__main__': pass
R='0042f70b 006e0970 006e0730 0062b070 006ab0e0 005bcafe 00637c80 006aa2e0 01223ec0 0122a5e0'.split(); fresh(*R)
for a in ('0042f70b','006e0970','006e0730'): sub(a,(r'g_bCompileFrontendDefinitions','GOnlyBuildStaticMaps'))
sub('0042f70b',(r', as named by landed code\)',')')); sub('006e0970',(r'\(bool, as named by the landed boot code\)','(bool)'))
sub('0062b070',(r'\bPInputManager\b','GPInputManager'),(r'^#include "engine/CInputManager.h"','#include "engine/CInputManager.h"\nextern CInputManager* GPInputManager;                 // 0x013B8388')); sub('006ab0e0',(r'\bPInputManager\b','GPInputManager'))
sub('00637c80',(r'^extern CRenderManager2D\* g_pRenderManager2D;','#include "engine/CRenderManager.h"\nextern CRenderManager* GPRenderManager;                 // 0x013B8384'),(r'\bg_pRenderManager2D\b','GPRenderManager'))
sub('005bcafe',(r'^extern CRenderManager2D\* g_pRenderManager2D;.*','class CRenderManager : public CRenderManager2D { };\nextern CRenderManager* GPRenderManager;                                               // 0x013B8384'),(r'\bg_pRenderManager2D\b','GPRenderManager'))
sub('006aa2e0',(r'^#define FABLE_RETAIL_CMAINGAMECOMPONENT\n','#define FABLE_RETAIL_CTHING_MANAGERACCESS\n#define FABLE_RETAIL_CTHING_GETTHINGMANAGER\n#define FABLE_RETAIL_CMAINGAMECOMPONENT\n'),(r'^extern bool g_DebugDrawStealth;.*','#define FABLE_RETAIL_CCLASSFACTORY\n#define FABLE_RETAIL_CTHINGMANAGER_DEBUGDRAWFLAGS   // DrawPerceptionDebug 0x013B8A80\n#include "engine/CThingManager.h"'),(r'g_DebugDrawStealth &&','GetThingManager().IsDrawingPerceptionDebug() &&'),(r'0x013B8640 and g_DebugDrawStealth 0x013B8A80 \(descriptive, data names not in the PDB lists\)','0x013B8640 (descriptive) and CThingManager::DrawPerceptionDebug 0x013B8A80 (Ego_d.pdb)'))
sub('01223ec0',(r'^long g_CCharStringInstanceCount = 0;.*','long CCharString::NoStrings = 0;                         // 0x013BD800'),(r'\+\+g_CCharStringInstanceCount','++NoStrings'),(r'--g_CCharStringInstanceCount','--NoStrings'),
 (r'\(the landed spelling g_CCharStringInstanceCount is kept; Ego_d\.pdb PUB32\n(//\s+)\?NoStrings@CCharString@@1JA, fable_string\.h\'s protected NoStrings, is queued for it\)',r'(Ego_d.pdb PUB32\n\1?NoStrings@CCharString@@1JA, protected in fable_string.h)'))
sub('0122a5e0',(r'^extern long g_CCharStringInstanceCount;.*\n',''),(r'\+\+g_CCharStringInstanceCount','++NoStrings'),(r'--g_CCharStringInstanceCount','--NoStrings'),
 (r"defines it\), under that row's landed spelling; Ego_d\.pdb PUB32\n(//\s+)\?NoStrings@CCharString@@1JA \(fable_string\.h's protected NoStrings\) is queued for it\.",r"defines it): Ego_d.pdb PUB32\n\1?NoStrings@CCharString@@1JA (protected in fable_string.h)."))
