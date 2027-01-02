"""real.py : compiles the rows of noself.tsv from the worktree's files with their catalog flags, and reads which names the object defines -> real.tsv: row, table name, status, names"""
import os,re,subprocess,sys
W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
cat=open(W+'rebuild/build_candidates.ps1',errors='replace').read(); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]); h=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); out=[]
for l in open(O+'noself.tsv'):
    a,me,s,u,fn=l.rstrip('\n').split('\t'); m=re.search(r"Address = '%s'(.*?)\n    }"%a,cat,re.S); f=re.search(r"CompilerFlags = '([^']+)'",m[1]); f=[x for x in (f[1].split() if f else []) if x not in('/O2','/Oy','/W3')]
    o=O+'o/%s.obj'%a; r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+'rebuild/src/compiled/'+s,o]+f,env=env,capture_output=True,text=True)
    if r.returncode or not os.path.exists(o): out.append((a,me,'COMPILE',r.stdout[-200:].replace('\n',' '))); print(out[-1]); continue
    d={x['name'] for x in coff(o)[1].values() if x['sec']>0}
    ok=h(me) in {h(x) for x in d}; out.append((a,me,'ok' if ok else 'NO',' '.join(sorted(x for x in d if x[0] in '?_@' and not x.startswith(('??_C','__real','??_7','??_R')))))); print(a,out[-1][2],flush=True)
open(O+'real.tsv','w').write(''.join('\t'.join(q)+'\n' for q in out))
