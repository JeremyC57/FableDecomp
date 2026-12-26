"""E4_CALLS_2, part 12: 0x0094B740 on the shared CIntelligentPointer / CTCGatherPointBase; 0x005BCAFE without a local CRenderManager; 0x00AE8810 keeps the free helper name"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
from g1 import sub
fresh('0094b740')
sub('0094b740',(r'^class CBaseObject;\nstruct CBaseIntelligentPointer \{(?s:.*?)^\};\n\nstruct CIntelligentPointerThing : (?s:.*?)^\};\n','#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CTCGatherPointBase.h"                      // RemoveAsUser 0x007FFDB0\n'),
 (r'^struct CTCPub \{.*\n    void RemoveCustomer\(CThing\* customer\);.*\n\};\n',''),(r'CTCPub\* pub;','CTCGatherPointBase* gatherPoint;'),(r'&pub\)','&gatherPoint)'),(r'pub->RemoveCustomer\(PBrain->PCreature\)','gatherPoint->RemoveAsUser(*PBrain->PCreature)'))
t,n=rd(path('005bcafe')); t=t.replace('class CRenderManager : public CRenderManager2D { };\n','class CRenderManager;                                                                  // derives from CRenderManager2D (Ego_r.pdb)\n').replace('GPRenderManager->Draw3DScaledText','((CRenderManager2D*)GPRenderManager)->Draw3DScaledText'); wr(path('005bcafe'),t,n)
t,n=rd(path('00ae8810')); t=re.sub(r'^class CAFile \{ public:\n    static (.*?)GetRelativeFilePath\((.*?)\n\};\n',lambda m:'class CAFile;\n',t,flags=re.S|re.M)
t=t.replace('CAFile::GetRelativeFilePath(','GetRelativePathName('); i=t.index('namespace NParticleEngine {'); t=t[:i]+'CCharString __fastcall GetRelativePathName(const CCharString& path, const CCharString& relativeTo);   // 0x00998570 (Ego_r.pdb: CAFile::GetRelativeFilePath, static)\n\n'+t[i:]; wr(path('00ae8810'),t,n)
