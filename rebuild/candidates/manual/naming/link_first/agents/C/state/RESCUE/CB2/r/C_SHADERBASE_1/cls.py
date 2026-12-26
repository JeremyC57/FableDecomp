import subprocess,re,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_h/'; R=S+'lanes/CB2/r/C_SHADERBASE_1/'; ST=S+'codex_review/kits/C_SHADERTAB_1/stage/'
fs={x[-12:-4]:x for x in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True,cwd=W).stdout.split()}
def txt(p): return open(ST+p if os.path.exists(ST+p) else W+p,encoding='latin-1').read()
rows=open(R+'hit.txt').read().split(); 
def body(t): return [l for l in t.split('\n') if l.strip() and not l.strip().startswith('//')]
out={}
for a in rows:
    t=txt(fs[a]); b=body(t); m=re.match(r'\s*#\s*include\s*"\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',b[0]) if len(b)==1 else None
    k='thin '+m[1] if m else ('local' if re.search(r'^\s*(class|struct)\s+CShaderBase\b[^;]*$',t,re.M) else ('direct' if 'engine/CShaderBase.h' in t else 'indirect'))
    out[a]=(k,'ST' if os.path.exists(ST+fs[a]) else '')
import collections
c=collections.defaultdict(list)
for a,(k,s) in out.items(): c[k.split()[0]].append(a+(':'+k.split()[1] if ' ' in k else '')+('*' if s else ''))
for k in c: print(k,len(c[k]),' '.join(c[k]))
