"""mkp.py KIT ROW [FROM] : patch of one row: base text (origin/FullDecomp-C) against r/KIT/e/ROW.cpp -> r/KIT/patches/ROW.patch"""
import sys,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad'; K,a=sys.argv[1:3]; R=f'{S}/lanes/CB2/r/{K}'; G=S+'/wt_cb2_g'
f=[l for l in subprocess.run(['git','-C',G,'ls-files','rebuild/src/compiled/%s/%s'%(a[:2],a[2:4])],capture_output=True,text=True).stdout.split() if l.endswith('_%s.cpp'%a)][0]
b=subprocess.run(['git','-C',G,'show','origin/FullDecomp-C:'+f],capture_output=True).stdout; T=f'{R}/mk'; 
for d,t in (('a',b),('b',open(f'{R}/e/{a}.cpp','rb').read())):
    q=f'{T}/{d}/{f}'; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(t)
d=subprocess.run(['git','diff','--no-index','--no-prefix','a/'+f,'b/'+f],cwd=T,capture_output=True).stdout.decode('utf-8','surrogateescape'); d=d.replace(f'diff --git a/{f} b/{f}',f'diff --git a/{f} b/{f}',1)
os.makedirs(R+'/patches',exist_ok=True); open(f'{R}/patches/{a}.patch','w',encoding='utf-8',errors='surrogateescape').write(d); print(a,d.count('\n'),'lines'); print(d[:200])
