# scan.py <addr>...: for each pool row, the retail-branch macro around the polymorphic class head, landed includer preambles defining it,
# and in that branch whether ctor / Alloc / Update are declared (preprocessed with the smallest preamble's defines).
import sys,os,re,subprocess,glob
A=os.environ['A']; W=os.environ['W']
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
def enclosing(t,pos):
    st=[]
    for l in t[:pos].splitlines():
        s=l.strip()
        if re.match(r'#\s*if',s): st.append(s)
        elif re.match(r'#\s*endif',s): st and st.pop()
        elif re.match(r'#\s*else',s) and st: st[-1]='ELSE '+st[-1]
    return st
for a in sys.argv[1:]:
    r=pool[a]; cls=r[2]; h=r[11]
    t=open(f'{W}/rebuild/include/{h}').read()
    heads=[m for m in re.finditer(r'^(?:class|struct) '+re.escape(cls)+r'\s*:\s*public',t,re.M)]
    print(f'== {a} {cls} heads={len(heads)}')
    for m in heads:
        enc=[e for e in enclosing(t,m.start()) if 'FABLE_ENGINE' not in e]
        print('   head at line',t[:m.start()].count('\n')+1,'enclosed by',enc)
    fs=subprocess.run(f'grep -rl "engine/{os.path.basename(h)}" {W}/rebuild/src | head -40',shell=True,capture_output=True,text=True).stdout.split()
    best=sorted(fs,key=lambda f:len(re.findall(r'^#define',open(f).read(),re.M)))[:2]
    for f in best:
        d=re.findall(r'^#define (FABLE_RETAIL_\w+)',open(f).read(),re.M)
        print('   preamble',os.path.basename(f),' '.join(d))
