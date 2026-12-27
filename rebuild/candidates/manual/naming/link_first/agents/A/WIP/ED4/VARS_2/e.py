"""comments that still name the old globals"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def sub(a,*S):
    t,n=rd(path(a))
    for x,y in S:
        t,k=re.subn(x,y,t,flags=re.M); assert k,(a,x)
    wr(path(a),t,n)
sub('00665860',(r'^// Globals: 0x013B8774 and 0x0129CB44 have no PDB data name.*$','// Globals: CDisplayEngine::GamePrimitiveDefaultFadeRangeRatio 0x013B8774 and NAVIGATOR_TYPE_FLYER 0x0129CB44 (Ego_r.pdb / FableWin.pdb).'))
for a in ('006e28d0','006e2dc0'): sub(a,(r'the world frame getter @ 0x00416225 on g_pWorld @ 0x013B86A0','CMainGameComponent::GetCurrentServerFrame @ 0x00416225 on CMainGameComponent::PMainGameComponent @ 0x013B86A0'))
sub('006e28a0',(r"^// Callee: the world's frame-counter getter @ 0x00416225 \(`mov eax,\[ecx\+48h\] ; ret`, called out of line on the\n// global world pointer @ 0x013B86A0; its manifest label \"DrawGetEnvironment\" is a propagated name\)\.",'// Callee: CMainGameComponent::GetCurrentServerFrame @ 0x00416225 (`mov eax,[ecx+48h] ; ret`), called out of line on\n// CMainGameComponent::PMainGameComponent @ 0x013B86A0.'))
sub('00a44660',(r'the running process 0x013D2838 \(the landed\n//   neighbours call it g_pScriptRunner\)\.','the running process 0x013D2838,\n//   CASuspendableProcess::PActiveProcess (Ego_r.pdb / FableWin.pdb).'))
sub('006e7410',(r'^// \?PActiveProcess@@3PAVCSuspendableProcessMicrothread@@A \(descriptive;.*?\)','// ?PActiveProcess@CASuspendableProcess@@1PAV1@A (Ego_r.pdb / FableWin.pdb)'))
sub('00cd5170',(r'so it is the extern CCharString::NullChar \(landed spelling\)','so it is CCharString::NullChar (Ego_r.pdb / FableWin.pdb)'))
for a in ('006e71f0','006e7820','00898c40'): sub(a,(r'\(Ego_r\.pdb / FableWin\.pdb\)\n// \(descriptive, the spelling of the landed 0x00A44660 InternalSwitchToProcess / 0x00A44880 RunSuspendableProcess that store it\) over\n','(Ego_r.pdb / FableWin.pdb), over\n'))
