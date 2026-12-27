"""hp.py KIT : header policy (gate step 2b) before a build: rows whose new text gains SHARED_HEADER_AVAILABLE / GENERIC_STRUCT over HEAD. Text = r/KIT/patch on origin/FullDecomp-C"""
import sys,os,re,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; K=sys.argv[1]; R=f'{S}/lanes/CB2/r/{K}'; G=S+'/wt_cb2_g'; os.chdir(G)
sys.path[:0]=[G+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',G+'/tools/decomp_pipeline']; sys.dont_write_bytecode=True
import hdr_gate as H
cat=H.catalog(); T=R+'/hp'; shutil.rmtree(T,ignore_errors=True); P=open(R+'/patch',encoding='utf-8',errors='surrogateescape').read(); F=sorted(set(re.findall(r'^--- a/(\S+)',P,re.M))); A={}
for f in F:
    A[f]=subprocess.run(['git','show','origin/FullDecomp-C:'+f],capture_output=True,check=True).stdout; os.makedirs(os.path.dirname(f'{T}/{f}'),exist_ok=True); open(f'{T}/{f}','wb').write(A[f])
r=subprocess.run(['git','apply',R+'/patch'],cwd=T,capture_output=True,text=True,env=dict(os.environ,GIT_CEILING_DIRECTORIES=R)); assert r.returncode==0,r.stderr[:400]
NH={os.path.basename(x)[:-2] for x in __import__('glob').glob(R+'/inc/engine/*.h') if not os.path.exists('rebuild/include/engine/'+os.path.basename(x))}
n=0
for f in F:
    g=sorted(H.warnings(open(f'{T}/{f}',encoding='utf-8',errors='replace').read(),f,H.module_of(f,cat))-H.warnings(A[f].decode('utf-8','replace'),f,H.module_of(f,cat)))
    if f.startswith('rebuild/src'): g+=['NEW HEADER of the kit, class '+c for c in sorted(set(H.DEF.findall(re.sub(r'//[^\n]*','',open(f'{T}/{f}',encoding='utf-8',errors='replace').read())))&NH)]   # 2026-12-27 C_OTHTAB_1: 00ab5d00 beside the kit's own new header
    if g and f.startswith('rebuild/src'): n+=1; print(f[-12:-4],'; '.join(g))
print('HP',K,'files',len(F),'rows that gain',n); shutil.rmtree(T,ignore_errors=True)
