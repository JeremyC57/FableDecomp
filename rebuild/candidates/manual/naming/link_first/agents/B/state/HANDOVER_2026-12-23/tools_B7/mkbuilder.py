# mkbuilder.py : writes naming_batch/respell_batch_b7.py (untracked, beside the shared builder): the shared text with one change, its pk_all step reads the kit's own self_symbols lines
# ($KITSELVES), as gate step 5 does after step 3. Without it a copy whose HEAD home is a mislabelled row the kit corrects would read NEQ in the build only. The gate is not touched.
import os,sys
W=os.environ['W']; d=W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/'; t=open(d+'respell_batch.py').read(); m=os.environ['S']+'/p9_b7/mirror'
a="hk = sh(['python3', '-I', '-B', pk,"; b="nk = sh(['python3', '-I', '-B', pk,"
assert t.count(a)==1 and t.count(b)==1
e="sh(['env', 'FABLE_ROOT="+m+"', 'python3', '-I', '-B', pk,"
# argv[2] (optional, a kit's CATALOG_EDITS.tsv): rows whose CompilerFlags the kit changes. Their NEW text (its `// Flags:` line has the new flags) is compiled and
# checked with those flags; HEAD's text keeps HEAD's flags. The shared builder reads HEAD's catalog for both and refuses a catalog edit in the tree.
FE={}
if len(sys.argv)>2:
    for l in open(sys.argv[2]).read().splitlines()[1:]:
        q=l.split('\t'); assert q[1]=='CompilerFlags' and q[2]=='-',l; FE[q[0]]=q[3]
t=t.replace(a,'hk = '+e).replace(b,'nk = '+e.replace(m,m+'_new') if FE else 'nk = '+e)
if FE:
    c="    r = sh(['python3', '-I', os.path.join(LT, 'c32x/fx/cc.py'), src, obj] + flags_of(kv))"; assert t.count(c)==1
    t=t.replace(c,"""    fl = flags_of(kv)
    if kv.get('Address', '').lower() in _FE or any('_%s.' % x in os.path.basename(src) for x in _FE):
        q = re.search(r'^// Flags:[ \\t]*(.*?)[ \\t]*$', open(src, encoding='utf-8', errors='replace').read(), re.M)
        if q: fl = q.group(1).split()
"""+c.replace('flags_of(kv)','fl'))
    c="    cf = kv.get('CompilerFlags', ''); f = re.search("; assert t.count(c)==1
    t=t.replace(c,"    cf = _FE.get(o, kv.get('CompilerFlags', '')); f = re.search(").replace('def flags_of(kv)','_FE = %r\ndef flags_of(kv)'%FE,1)
open(d+'respell_batch_b7.py','w').write(t)
import shutil; shutil.rmtree(m,ignore_errors=True); os.makedirs(m+'/rebuild/oracles')
for x in os.listdir(W):
    if x not in ('rebuild','.git'): os.symlink(W+'/'+x,m+'/'+x)
for x in os.listdir(W+'/rebuild'):
    if x!='oracles': os.symlink(W+'/rebuild/'+x,m+'/rebuild/'+x)
for x in os.listdir(W+'/rebuild/oracles'):
    if x!='self_symbols.tsv': os.symlink(W+'/rebuild/oracles/'+x,m+'/rebuild/oracles/'+x)
new={l.split('\t')[0]:l for l in open(sys.argv[1]).read().splitlines()}; L=open(W+'/rebuild/oracles/self_symbols.tsv').read().rstrip('\n').split('\n'); s={l.split('\t')[0] for l in L}
open(m+'/rebuild/oracles/self_symbols.tsv','w').write('\n'.join([new.get(l.split('\t')[0],l) for l in L]+[l for a,l in new.items() if a not in s])+'\n'); print('builder ok; mirror self lines',len(new))

if FE:
    n=m+'_new'; shutil.rmtree(n,ignore_errors=True); os.makedirs(n+'/rebuild')
    for x in os.listdir(m):
        if x!='rebuild': os.symlink(os.path.realpath(m+'/'+x),n+'/'+x)
    for x in os.listdir(m+'/rebuild'):
        if x!='build_candidates.ps1': os.symlink(m+'/rebuild/'+x if x=='oracles' else os.path.realpath(m+'/rebuild/'+x),n+'/rebuild/'+x)
    raw=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig',newline='').read()
    for a,f in FE.items():
        import re; k=re.search(r"        Address = '%s'\r?(\n)"%a,raw); z=raw.index('    }',k.end()); b=raw[k.end():z]; assert 'CompilerFlags' not in b
        nl='\r\n' if '\r\n' in b else '\n'; i=b.index('        PassPattern'); raw=raw[:k.end()]+b[:i]+"        CompilerFlags = '%s'"%f+nl+b[i:]+raw[z:]
    open(n+'/rebuild/build_candidates.ps1','w',encoding='utf-8-sig',newline='').write(raw); print('flags of',len(FE),'rows')
