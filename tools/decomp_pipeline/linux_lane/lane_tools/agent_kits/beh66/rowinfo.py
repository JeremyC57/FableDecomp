# rowinfo.py <addr>...: retail shape (push size, call/jmp targets), landed callee leaves, PDB names for the pool row's class.
import sys,os,re,subprocess,glob
W=os.environ['W']; EXE=os.environ['FABLE_EXE']
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
def leaf_of(addr):
    a=addr.lower().zfill(8)
    fs=glob.glob(f'{W}/rebuild/src/compiled/{a[0:2]}/{a[2:4]}/*_{a}.cpp')
    out=[]
    for f in fs:
        m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); out.append((os.path.basename(f),m.group(1) if m else '?'))
    return out
for a in sys.argv[1:]:
    r=pool[a]; n=int(r[1]); cls=r[2]
    d=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{a}',f'--stop-address=0x{int(a,16)+n:x}',EXE],capture_output=True,text=True).stdout
    ins=[l.split('\t')[-1].strip() for l in d.splitlines() if re.match(r'\s+[0-9a-f]+:\t',l)]
    print(f'== {a} {cls} len={n} shape={r[4]} size={r[5]} hdr={r[11] if len(r)>11 else ""}')
    print('   '+' ; '.join(ins))
    for t in re.findall(r'(?:call|jmp)\s+0x([0-9a-f]+)',' '.join(ins)):
        if t in ('bfea1a',): continue
        print('   callee',t,leaf_of(t))
    p=subprocess.run(['python3',os.path.dirname(__file__)+'/pdb.py',cls,r'(\?\?0|\?Alloc@|\?Update@)'],capture_output=True,text=True,env=os.environ).stdout
    print('   '+p.strip().replace('\n','\n   '))
