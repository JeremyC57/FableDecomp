"""mk.py: names the readers want changed. NAMES.tsv: old, new, state, reader, rows (count), example row. chk: python3 mk.py chk OBJ... lists symbols of objects that a reader renames."""
import sys,os,re,collections,glob,struct
S='/tmp/claude-0/s/912842151751/scratchpad'; D=S+'/r2/names/'
def build():
    N=collections.defaultdict(list)
    for r in ('R1','R2','R3','R4'):
        for f in sorted(glob.glob(f'{S}/r2/{r}/PLAN*.tsv')):
            pass
            L=[l.split('\t') for l in open(f,errors='replace').read().splitlines()]; h=L[0]
            for p in L[1:]:
                d=dict(zip(h,p)); st=(d.get('state') or '?').split()[0]
                o=[x.strip() for x in re.split(r' \| | ; |; (?=[?_])',d.get('old_names','')) if x.strip()]; n=[x.strip() for x in re.split(r' \| | ; |; (?=[?_])',d.get('new_names','')) if x.strip()]
                for i,x in enumerate(o):
                    if x[0] not in '?_@' or x in n: continue
                    y=n[i] if len(n)==len(o) else ' | '.join(n)[:400]
                    N[(x,y)].append((st,r,d['row']))
    with open(D+'NAMES.tsv','w') as w:
        w.write('old\tnew\tstates\treaders\trows\texample\n')
        for (o,n),v in sorted(N.items()): w.write('\t'.join((o,n,','.join(sorted({x[0] for x in v})),','.join(sorted({x[1] for x in v})),str(len({x[2] for x in v})),v[0][2]))+'\n')
    print('pairs',len(N),'old names',len({k[0] for k in N}))
def syms(p):
    d=open(p,'rb').read(); 
    if len(d)<20: return set()
    po,n=struct.unpack_from('<II',d,8); st=po+18*n; out=set(); i=0
    while i<n:
        b=d[po+18*i:po+18*i+18]
        s=d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0] if b[:4]==b'\0\0\0\0' else b[:8].rstrip(b'\0')
        out.add(s.decode('latin1')); i+=1+b[17]
    return out
if __name__=='__main__':
    if sys.argv[1]=='build': build()
    else:
        T=collections.defaultdict(list)
        for l in open(D+'NAMES.tsv').read().splitlines()[1:]: p=l.split('\t'); (p[1][:1] in '?_' and p[1]!='' and set(p[2].split(','))&{'READY','COMPILED'}) and T[p[0]].append(p[1:])
        for o in sys.argv[2:]:
            for s in sorted(syms(o)&set(T)):
                for t in T[s]: print(os.path.basename(o),s,'->',*t[:4],sep='\t')
