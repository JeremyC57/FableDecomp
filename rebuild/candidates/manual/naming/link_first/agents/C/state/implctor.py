# implctor.py: landed rows whose own function is a non-template default constructor and whose file + includes hold no definition X() with a body (switched-off bodies count as present: lower bound)
import os,re,glob,subprocess,collections
R='rebuild/'; cache={}
def raw(p):
    if p not in cache:
        t=open(p,errors='replace').read(); cache[p]=(re.findall(r'(?m)^\s*#\s*include\s+["<]([^">]+)[">]',t),re.sub(r'//[^\n]*','',t))
    return cache[p]
def text(p,seen):
    if p in seen or not os.path.exists(p): return ''
    seen.add(p); inc,o=raw(p); out=[o]
    for h in inc: out.append(text(R+h[3:] if h.startswith('../src/') else R+'include/'+h,seen))
    return ''.join(out)
n=0; out=[]
for p in glob.glob(R+'src/compiled/*/*/*.cpp'):
    with open(p,errors='replace') as f: h=f.read(3000)
    m=re.search(r'(?m)^// Leaf: (\?\?0([A-Za-z_]\w*)@(\S*)@?QAE@XZ)\s*$',h)
    if not m: continue
    n+=1; c=m[2]
    if not re.search(r'\b%s\s*\(\s*(void)?\s*\)\s*(throw\s*\(\))?\s*(:[^;{]*)?\{'%c,text(p,set())): out.append((p[-12:-4],m[1],p))
S=os.environ['S']; open(S+'/research/implctor.tsv','w').write(''.join('\t'.join(x)+'\n' for x in sorted(out)))
print('default constructors',n,'without a written body',len(out))
