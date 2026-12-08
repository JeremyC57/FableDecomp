# autovm.py <batchdir> <addr>...: VM-header rows: opt-in + row with Needs macros.
import sys,os,re,subprocess
A=os.environ['A']; W=os.environ['W']
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
d=sys.argv[1]
for a in sys.argv[2:]:
    r=pool[a]; cls=r[2]; h=r[11]; ctor=r[6]
    t=open(f'{W}/rebuild/include/{h}').read()
    vm=re.search(r'#ifdef (FABLE_RETAIL_\w+_VIRTUAL_MODEL)',t)
    if not vm: print(a,cls,'NO VM'); continue
    vm=vm.group(1)
    nd=re.search(r'Needs \(defined by the including row[^:]*:([^\n]*)',t)
    needs=re.findall(r'FABLE_RETAIL_\w+',nd.group(1)) if nd else ['FABLE_RETAIL_CAISTATEGROUPBASE','FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS']
    # sets for ctor
    p=subprocess.run(['python3',A+'/tools/pdb.py',cls,re.escape(f'??0{cls}@@QAE@XZ')],capture_output=True,text=True).stdout.split()
    s=[x.split(':')[0] for x in p[1:]]; srcs=' + '.join({'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d.pdb'}[x] for x in s)+('' if len(s)>1 else ', one PDB')
    o=subprocess.run(['python3',A+'/tools/optin.py',cls,a,ctor,srcs],capture_output=True,text=True,env=dict(os.environ,BRANCH=vm,VIA_GETNAME='1'))
    mac=o.stdout.strip().splitlines()[-1] if o.returncode==0 else 'ERR'
    if 'ALLOC_DECLS' not in mac: print(a,cls,'OPTIN FAIL',o.stdout,o.stderr); continue
    mac=mac.split()[-1]
    defs=needs+['FABLE_RETAIL_CINTELLIGENTPOINTER',vm,'FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC',mac]
    seen=[]; [seen.append(x) for x in defs if x not in seen]
    o=subprocess.run(['python3',A+'/tools/mkrow.py',d,a,','.join(seen)],capture_output=True,text=True); print(o.stdout.strip(),o.stderr.strip()[-300:])
