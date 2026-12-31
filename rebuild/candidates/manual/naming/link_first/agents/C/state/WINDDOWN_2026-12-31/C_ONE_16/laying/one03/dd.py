import subprocess,sys,re,difflib,os
L=os.environ['L']; U=L+'/v12/one03/'; a=sys.argv[1]; ln=sys.argv[2]
n=re.search(r'(?m)^// Leaf: (\S+)',open(U+'src/%s.cpp'%a,encoding='latin-1').read()); n=n[1] if n and n[1].count('@@')>1 else [l.split('\t')[1] for l in open('/tmp/claude-0/s/912842151751/scratchpad/wt_coord/rebuild/oracles/self_symbols.tsv') if l.startswith(a)][0]
def nz(s):
    s=re.sub(r'\s+',' ',s).strip(); m=re.match(r'(call|j\w+) (0x\w+)$',s)
    if m: return m[1]
    return re.sub(r'(?<!\+ )(?<!- )\b0x[0-9a-f]{6,}|\b0$','X',s)
o=[]; r=[]
for l in subprocess.run(['python3',L+'/t/odis.py',U+'obj/%s.obj'%a,n],capture_output=True,text=True,errors='replace').stdout.split('\n'):
    m=re.match(r'\s*([0-9a-f]+) (\S+)(\s+(.*?))?(   (.*))?$',l)
    if m: o.append((int(m[1],16),nz(m[2]+' '+(m[4] or '')),m[6] or ''))
b=int(a,16)
for l in subprocess.run(['python3',L+'/t/xdis.py',a,ln],capture_output=True,text=True).stdout.split('\n'):
    m=re.match(r'(\w{8}) (.*)',l)
    if m: r.append((int(m[1],16)-b,nz(m[2]),m[2]))
for t,i,j,k,l in difflib.SequenceMatcher(None,[x[1] for x in o],[x[1] for x in r],False).get_opcodes():
    if t!='equal':
        print('--',t)
        for x in o[i:j]: print('  ours %4x %s  %s'%x)
        for x in r[k:l]: print('  exe  %4x %s | %s'%x)
