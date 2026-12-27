import re,os,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'; I=L+'in/C_ALLOC_2/'
R=[l.rstrip('\n').split('\t') for l in open(S+'research/ALLOC_ARG.tsv')]
rows=[q[0] for q in R if re.fullmatch('[0-9a-f]{8}',q[0])]
used={}
for f in glob.glob(L+'in/*/rows.txt')+glob.glob(S+'lanes/CB[123]/in/*/rows.txt'):
    if 'C_ALLOC_2/' in f or '/ZZ' in f: continue
    for r in open(f).read().split(): used.setdefault(r,[]).append(f.split('/')[-4]+':'+f.split('/')[-2])
files={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled/*.cpp'],capture_output=True,text=True).stdout.split()}
out=open(L+'r/al4.tsv','w'); c={}
for r in rows:
    if r in used or r in ('00800380','00800ca0'): out.write(f'{r}\tUSED {used.get(r)}\n'); continue
    if os.path.exists(I+f'src/{r}.cpp'): continue
    t=open(files[r],encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n'); o=t
    sh='SHARED' if re.search(r'#include "stlport/',t) else ''
    n=0
    for k,a in (('vector','T'),('list','T'),('_List_base','T'),('_Vector_base','T'),('deque','T')):
        def f1(m):
            global n; n+=1
            return m.group(1)+f'template <class {m.group(2)}, class _Alloc = allocator<{m.group(2)}> > {m.group(3)} {k}'+m.group(4)
        t=re.sub(r'^(\s*)template ?<(?:class|typename) (\w+)> ?(class|struct) '+k+r'\b(\s*[:{;])',f1,t,flags=re.M)
    if n and not re.search(r'class allocator\b',o):
        m=re.search(r'^\s*template <class \w+, class _Alloc = allocator',t,re.M); t=t[:m.start()]+'\ntemplate <class _Tp> class allocator;'+t[m.start():]
    st='AUTO' if n else 'HAND'; c[st+sh]=c.get(st+sh,0)+1
    out.write(f'{r}\t{st} {sh}\t{len(o.splitlines())}\t{files[r]}\n')
    if n: open(I+f'src/{r}.cpp','w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
print(c)
