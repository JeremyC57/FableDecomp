"""probe.py : does the object of the home (the constructor's own row) hold the row's function, equal to Fable.exe? Then the row can be a thin row of the home."""
import os,sys,re,subprocess; _a=sys.argv; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import *
K=os.environ['L']+'/kit_CLEAN/'; show=lambda f: subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True).stdout.decode('utf8','replace')
FS={f[-12:-4]:f for f in subprocess.check_output(['git','-C',W,'ls-files','rebuild/src/compiled'],text=True).split()}; CAT=show('rebuild/build_candidates.ps1')
def info(a): i=CAT.index("Address = '%s'"%a); return CAT[i:CAT.index('\n    }',i)]
def comp(a):
    e=info(a); fl=re.search(r"CompilerFlags = '([^']*)'",e); o=K+'o/%s.obj'%a; d=K+'src/'+os.path.dirname(FS[a])[len('rebuild/'):]; os.makedirs(d,exist_ok=True); s=d+'/'+os.path.basename(FS[a]); open(s,'w',encoding='utf8').write(show(FS[a]))
    subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',s,o]+(fl[1].split() if fl else []),cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True); return funcs(o) if os.path.exists(o) else None
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1') if l.count('\t')>1}
for l in open(os.environ['KEEP']+'/st2/CLEANUP.tsv').read().splitlines()[1:]:
    r,h=l.split('\t')[:2]; n=SS.get(r) or re.search(r'//\s*Leaf:\s*(\S+)',show(FS[r]))[1]; H=comp(h); R=comp(r)
    if not H or not R: print(r,h,'NO OBJECT',bool(H),bool(R)); continue
    st=[x[:70] for x,(s,b,q) in R.items() if s!=2 and x!=n]
    v='not in the home' if n not in H else 'in the home, kind %s, %s'%(H[n][0],Z7.eq(H[n][1],H[n][2],int(r,16)) or 'EQ')
    print(r,h,n[:80],'|',v,'| row kind',R[n][0] if n in R else '-','| strong in the row',st,'| home include', re.findall(r'#include "\.\./src[^"]*"',show(FS[h])),flush=True)
