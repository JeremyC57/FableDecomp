"""fitcure.py TEXTDIR OUTDIR ROW... : cuts a cure text down to what ruling R4b allows: declaration lines without evidence (declproof: OPEN) go, the rest is compiled and proved again; prints one line per row:
 OK / STOP reason, pairs of CURE scope right before -> after. Writes OUTDIR/ROW.cpp and $L/cure/FIT.tsv (the proof lines of the final text)."""
import os,sys,re
sys.path.insert(0,os.environ['KEEP']); av=sys.argv[1:]; sys.argv[1:]=[]
import declproof as DP, curetable as C
L=os.environ['L']; IN,OU=av[0],av[1]; os.makedirs(OU,exist_ok=True); FT=L+'/cure/FIT.tsv'
def pairs(a,obj):
    F=C.read(obj)[0]; return {x[:2] for x in C.P[a] if x[1] not in F or F[x[1]][:2]==C.home(x[0]).get(x[1],(0,0))[:2]}
for a in av[2:]:
    t=open(IN+'/%s.cpp'%a,errors='surrogateescape').read(); cut=[]; bad=set()
    add=[]
    for step in range(5):
        r=[l.split('\t') for l in DP.proof(a,t)]
        if len(r)==1 and 'COMPILE' in r[0][1]: break
        op=[q[1] for q in r if q[2].startswith('OPEN')]
        if not op: break
        t2=t
        for h in op:      # the holder that the own function calls is declared instead (EXTRA_RULES, LF21)
            m=re.search(r'(?m)^template <>.*;   // 0x%s\n'%h.upper(),t2); hd=DP.HOLD.get((a,h)); d=hd and DP.TD.decl(hd[0]); 
            if not m: continue
            l='%s   // 0x%08X\n'%(d,hd[1]) if d and '0x%08X\n'%hd[1] not in t2 and hd[1] not in bad else ''
            if l: add.append(hd[1])
            t2=t2[:m.start()]+l+t2[m.end():]
        if t2==t: break
        t=t2; cut+=op
    if 'COMPILE' in r[0][1]: print(a,'STOP does not compile',['%08x'%x for x in add]); continue
    h=pairs(a,DP.O+'/h.obj'); n=pairs(a,DP.O+'/n.obj'); w=r[-1]; st=[]
    if 'CHANGED' in w[2]: st.append(w[2])
    if not re.search(r'used elsewhere 0:',w[4]): st.append(w[4])
    if 'wrong now 0' not in w[5]: st.append(w[5])
    if 'without a landed home 0' not in w[5]: st.append('NOTE '+w[5]+' '+w[6])
    if not w[7].startswith('other new undefined 0'): st.append('NOTE '+w[7])
    if any(q[2].startswith('OPEN') for q in r[:-1]): st.append('OPEN left')
    if h-n: st.append('LOST %s'%[x[0] for x in h-n])
    if not n-h: st.append('NOTHING CURED')
    print(a,'STOP' if [x for x in st if not x.startswith('NOTE')] else 'OK','%d -> %d of %d right; cut %s; holders %s; %s'%(len(h),len(n),len(C.P[a]),' '.join(cut) or '-',' '.join('%08x'%x for x in add) or '-',' | '.join(st)[:420]))
    open(OU+'/%s.cpp'%a,'w',errors='surrogateescape').write(t)
    k=[l for l in open(FT)] if os.path.exists(FT) else []; open(FT,'w').write(''.join(l for l in k if l[:8]!=a)+''.join('\t'.join(q)+'\n' for q in r))
