"""copies.py ROW.. : in $L/try/ROW.obj, every function with a home in self_symbols, bytes against retail there; lists the ones that differ, and names without a home"""
import sys,os,re,struct
W=os.environ['W']; sys.argv,args=[sys.argv[0],os.environ['L']+'/try/'+sys.argv[1]+'.obj','x'],sys.argv[1:]
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
src=open(os.environ['L']+'/tools/dcmp.py').read(); exec(src[src.index("d=open(os.environ['FABLE_EXE']"):src.index('p,c=sys.argv')])
own={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: own.setdefault(q[1],[]).append(q[0])
for r in args:
    p=os.environ['L']+'/try/'+r+'.obj'; D=open(p,'rb').read(); s,y=coff(p); out=[]; eq=0
    for v in y.values():
        n=v['name']
        if v['sec']<=0 or not n.startswith('?') or n.startswith('??_C') or '?A0x' in n: continue
        k=v['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16); ch=struct.unpack_from('<I',D,20+40*k+36)[0]
        if not ch&0x20: continue
        if r in own.get(n,[]): continue
        b=D[pr:pr+sz]; m={q for ra,i,t in s[k]['rel'] for q in range(ra,ra+4)}
        if n not in own: out.append('no home '+n[:110]); continue
        a=own[n][0]; R=rd(int(a,16),len(b)); w=[q for q in range(len(b)) if q not in m and b[q]!=R[q]]
        if w: out.append('DIFF %s +%x of %d %s'%(a,w[0],len(b),n[:100]))
        else: eq+=1
    print(r,'copies equal:',eq,*['\n   '+o for o in out])
