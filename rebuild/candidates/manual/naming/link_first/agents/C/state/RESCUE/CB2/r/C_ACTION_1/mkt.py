import subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; A=S+'lanes/CB2/r/C_ACTION_1/'; W=S+'wt_cb2_h'
def sh(a):
    p=subprocess.check_output(['git','-C',W,'ls-files','rebuild/tests/*_%s_test.cpp'%a],text=True).split()[0]; return subprocess.check_output(['git','-C',W,'show','HEAD:'+p]).decode('latin-1')
def ed(a,k,new):
    t=sh(a); nl='\r\n' if '\r\n' in t else '\n'; assert t.count(k)==1,(a,t.count(k)); i=t.index(k); t=t[:i]+new.replace('\n',nl)+t[i:]; open(A+'et/%s.cpp'%a,'w',encoding='latin-1',newline='').write(t)
ed('00718710','extern "C" void __cdecl UnusedActionBoundary68()','extern "C" void __cdecl UnusedActionBoundary68b(){ printf("Unexpected ?FinishAction@CCreatureAction_ReloadMissileWeapon@@UAEXXZ\\n"); fflush(stdout); exit(16); }\n#pragma comment(linker,"/alternatename:?FinishAction@CCreatureAction_ReloadMissileWeapon@@UAEXXZ=_UnusedActionBoundary68b")\n')
ed('008beb40','#pragma comment(linker, "/alternatename:?AllowsCombinationAnims@CCombatActionBase@@UBE_NXZ','#pragma comment(linker, "/alternatename:?IsUsingAnimationMovement@CCreatureAction_BeingForcePushed@@UBE_NXZ=_nf425_unused_slot")\n')
