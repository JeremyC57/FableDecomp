import os,subprocess
S=os.environ['S'];V=os.environ['L']+'/r/C_FILLINSERT_1/v/'; W=S+'/wt_coord'
fl=subprocess.run(['git','-C',W,'ls-files','rebuild/src'],capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout.split()
D=lambda *x:''.join('#define FABLE_RETAIL_%s\n'%y for y in x)
A=D('PASS22_CPSCLIGHT_DATABASE_SERIALISE','STLP_RANDOM_ACCESS_COPY_BACKWARD')
for a in '00a91640 00b21e90'.split():
    f=[x for x in fl if x.endswith('_%s.cpp'%a)][0]; t=subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True,stdin=subprocess.DEVNULL).stdout.decode('latin-1')
    i=t.index('\n#')+1
    for n,x in (('h',''),('n',A),('m',A+D('STLP_VECTOR_RESIZE_OUTOFLINE'))): open(V+a+'_%s.cpp'%n,'w',encoding='latin-1').write(t[:i]+x+t[i:])
