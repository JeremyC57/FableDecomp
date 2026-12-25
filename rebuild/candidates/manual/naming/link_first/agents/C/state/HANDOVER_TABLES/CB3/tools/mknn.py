# mknn.py ANA.tsv OUTDIR ROWS_OUT: drafts for NONAME rows with the cure "drop ~X();" in the row itself (no other editor): the bodyless destructor line goes, with a comment that stood only for it
import os,re,sys,glob,collections
L=os.environ['L'];os.chdir(os.environ['W']); idx={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}; D=sys.argv[2]; os.makedirs(D,exist_ok=True)
R=collections.OrderedDict(); odd=[]
for l in open(sys.argv[1]).read().split('\n')[1:]:
    c=l.split('\t')
    if len(c)>6 and c[6]=='row': R.setdefault(c[0],set()).add(re.search(r'~(\w+)\(',c[5])[1])
for r,X in R.items():
    t=open(idx[r],newline='',errors='surrogateescape').read(); ls=t.splitlines(True); o=[]; gone=[]
    for l in ls:
        k=l.split('//')[0]
        if any(re.fullmatch(r'\s*(virtual\s+)?~\s*%s\s*\(\s*(void)?\s*\)\s*;\s*'%x,k) for x in X): gone.append(l.strip()); continue
        o.append(l)
    n=''.join(o)
    if len(gone)<len(X): odd.append((r,sorted(X),gone)); 
    if not gone: continue
    n=re.sub(r'(?m)^(\s*(public|protected|private):)[ \t]*(\r?\n)\s*(?=\};)','',n) if False else n
    open(f'{D}/{r}.cpp','w',newline='',errors='surrogateescape').write(n)
    print(r,' | '.join(gone)[:200])
open(sys.argv[3],'w').write('\n'.join(r for r in R if os.path.exists(f'{D}/{r}.cpp'))+'\n'); print('odd',odd)
