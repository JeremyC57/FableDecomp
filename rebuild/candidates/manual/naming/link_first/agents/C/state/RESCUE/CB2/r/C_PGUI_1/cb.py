# controls of 0043cb60's test: the call goes to a wrong function in the place of the row's
import os,sys
from pathlib import Path
S=os.environ['S']; W=S+'/wt_cb2_h'; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; import verify_and_land as V
R=Path(S+'/lanes/CB2/r/C_PGUI_1'); os.environ['FABLE_HDR_OVERLAY']=str(R/'inc'); e=V.env(); s=(R/'et/0043cb60.cpp').read_text()
N='??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z'; P='#pragma comment(linker, "/alternatename:@Destroy@12=%s")\n'%N; assert s.count(P)==1
bad={'never':'*(void***)o = T; return o;','twice':'*(void***)o = T; if (f & 1) { operator delete(o); operator delete(o); } return o;','table':'if (f & 1) operator delete(o); return o;','always':'*(void***)o = T; operator delete(o); return o;','right by hand':'*(void***)o = T; if (f & 1) operator delete(o); return o;'}
print('0043cb60 row',V.behaviour_of(s,'cb_0','0043cb60_TEST PASS',R/'em',e,R/'e/0043cb60.obj'))
for i,(n,x) in enumerate(bad.items()):
    u=s.replace(P,'').replace('int main()','static void* T[1] = { (void*)&Destroy };\nextern "C" void* __fastcall Destroy(void* o, int, unsigned int f) { %s }\nint main()'%x)
    print('0043cb60',n,V.behaviour_of(u,'cb_%d'%(i+1),'0043cb60_TEST PASS',R/'em',e))
