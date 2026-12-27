"""hinfo.py ADDR.. : a home and everything known about it: size, landed names of the retail callers and callees, manifest names, claims of names in other sources (FSE etc. left to the reader)"""
import sys,os,subprocess,re,struct
sys.path.insert(0,os.environ['L']+'/tools'); from gdt import rd
SS={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t'); SS[q[0]]=q[1]
F={x.rsplit('_',1)[1][:8]:x for x in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if x.endswith('.cpp')}
MF={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t'); MF[q[0]]=q[2]+'::'+q[1]
def leaf(a):
    if a in SS: return SS[a]
    if a in F:
        m=re.search(r'(?m)^// Leaf: (\S+)',open(F[a],errors='replace').read()); return m[1] if m else '(landed)'+F[a].rsplit('/',1)[1]
    return 'NOT LANDED '+MF.get(a,'?')
def dem(n):
    if n[:1] not in '?': return n
    o=subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]; return re.sub(r'\b(public|private|protected): |\bvirtual |__thiscall |__fastcall |\b(class|struct|enum) ','',o)[:150]
for a in sys.argv[1:]:
    print('##',a,dem(leaf(a)),'| manifest',MF.get(a,'?')[:80])
    r=subprocess.run(['python3',os.environ['L']+'/tools/xr.py',a],capture_output=True,text=True).stdout; c=sorted(set(re.findall(r"in ([0-9a-f]{8})",r))); d=re.findall(r"\('(\w+)', '([0-9a-f]{8})', '(?!in )([^']*)'",r)
    for x in c[:7]: print('   <-',x,dem(leaf(x)))
    if len(c)>7: print('   ..',len(c),'callers')
    for x in d[:4]: print('   ref',x)
