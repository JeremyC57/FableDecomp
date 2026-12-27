# trial: the four rows that include the shared header, with the body of operator= from the header (size form)
import os,subprocess
S=os.environ['S'];R=os.environ['L']+'/r/C_ANIMENTRY_1/v/'; W=S+'/wt_coord'
fl=subprocess.run(['git','-C',W,'ls-files','rebuild/src'],capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout.split()
A='#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE\n#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27\n#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY\n'
for a in '005e0e70 005e1cb0 005e21f0 005e2fb0'.split():
    f=[x for x in fl if x.endswith('_%s.cpp'%a)][0]; t=subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True,stdin=subprocess.DEVNULL).stdout.decode('latin-1')
    open(R+a+'_h.cpp','w',encoding='latin-1').write(t)
    i=t.index('#define'); u=t[:i]+A+t[i:]; open(R+a+'_n.cpp','w',encoding='latin-1').write(u)
    for x in ('_ASSIGN_EARLY_RETURN','_RELEASE_MEMBER'): u=u.replace('#define FABLE_RETAIL_CIVCOUNTEDPOINTER%s\n'%x,'')
    open(R+a+'_m.cpp','w',encoding='latin-1').write(u)
