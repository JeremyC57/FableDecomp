"""mkt.py KIT ROW... : patch of the row's test: base text (origin/FullDecomp-C) against r/KIT/et/ROW.cpp -> r/KIT/patches/ROW.test.patch"""
import sys,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad'; K=sys.argv[1]; R=f'{S}/lanes/CB2/r/{K}'; G=S+'/wt_cb2_g'; T=f'{R}/mk'
for a in sys.argv[2:]:
    f=[l for l in subprocess.run(['git','-C',G,'ls-files','rebuild/tests/%s/%s'%(a[:2],a[2:4])],capture_output=True,text=True).stdout.split() if l.endswith('_%s_test.cpp'%a)][0]
    b=subprocess.run(['git','-C',G,'show','origin/FullDecomp-C:'+f],capture_output=True).stdout
    for d,t in (('a',b),('b',open(f'{R}/et/{a}.cpp','rb').read())):
        q=f'{T}/{d}/{f}'; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(t)
    d=subprocess.run(['git','diff','--no-index','--no-prefix','a/'+f,'b/'+f],cwd=T,capture_output=True).stdout.decode('utf-8','surrogateescape')
    os.makedirs(R+'/patches',exist_ok=True); open(f'{R}/patches/{a}.test.patch','w',encoding='utf-8',errors='surrogateescape').write(d); print(a,d.count('\n'),'lines')
