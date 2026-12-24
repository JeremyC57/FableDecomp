"""pt.py KIT ROW... : reader's text of the rows (origin/FullDecomp-C + r/KIT/patch) -> r/KIT/e/ROW.cpp ; prints it without comment lines"""
import sys,os,re,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; K=sys.argv[1]; R=f'{S}/lanes/CB2/r/{K}'; G=S+'/wt_cb2_g'; T=R+'/pt'; shutil.rmtree(T,ignore_errors=True); os.makedirs(R+'/e',exist_ok=True)
P=open(R+'/patch',encoding='utf-8',errors='surrogateescape').read(); F=re.findall(r'^--- a/(\S+)',P,re.M)
for f in F:
    os.makedirs(os.path.dirname(f'{T}/{f}'),exist_ok=True); open(f'{T}/{f}','wb').write(subprocess.run(['git','-C',G,'show','origin/FullDecomp-C:'+f],capture_output=True).stdout)
r=subprocess.run(['git','apply',R+'/patch'],cwd=T,capture_output=True,text=True,env=dict(os.environ,GIT_CEILING_DIRECTORIES=R)); assert r.returncode==0,r.stderr[:300]
for a in sys.argv[2:]:
    f=[x for x in F if x.endswith('_%s.cpp'%a)][0]; shutil.copy(f'{T}/{f}',f'{R}/e/{a}.cpp'); print('=====',a,f); print('\n'.join(l[:200] for l in open(f'{R}/e/{a}.cpp',errors='replace').read().split('\n') if not l.startswith('//')))
shutil.rmtree(T,ignore_errors=True)
