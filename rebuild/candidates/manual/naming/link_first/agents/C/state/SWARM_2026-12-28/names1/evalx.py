"""evalx.py: reads the objects of a stage against HEAD's, Fable.exe and the wanted names. evaluate(rows, H, N, WANT) -> {row: dict}"""
from prove import *
ANON=re.compile(r'\?A0x[0-9a-f]{8}')
def nn(s): return ANON.sub('?A0x',s)
def selfname(a,sm,cand):
    """the symbol of the row's own function in the object: the wanted / HEAD name when defined"""
    D={n for s in sm['secs'] for n,v,c in s[3]}; D2={nn(n):n for n in D}
    for x in cand:
        if x and x in D: return x
        if x and nn(x) in D2: return D2[nn(x)]
def evaluate(rows,H,N,WANT):
    R={}
    for a in rows:
        h,n=H[a],N.get(a)
        if n is None: continue
        v,M,why=compare(h,n); r=dict(v=v,why=why,map={k:sorted(x) for k,x in M.items()},own=None,left=[],other=[],done=[],selfok=None); R[a]=r
        if n['secs'] is None: continue
        hs=P.get(a+'#self',''); w=WANT.get(a)
        me=selfname(a,n,[w,hs]+[y for x in [hs] for y in M.get(x,())]); r['self']=me; r['selfok']=(w is None and nn(me or '')==nn(hs or '')) or (w is not None and nn(me or '')==nn(w))
        if not me and hs:                                                      # another name than expected: the function with HEAD's bytes and places
            z=func(h,selfname(a,h,[hs]) or '')
            if z:
                k=(z[0],[q[:2] for q in z[1]])
                for s in n['secs']:
                    if s[0].startswith('.text'):
                        for q in s[3]:
                            if q[0][:1]!='$' and not me:
                                f=func(n,q[0])
                                if f and (f[0],[u[:2] for u in f[1]])==k and len(f[0])>5: me=q[0]
            r['self']=me; r['selfok']=False
        f=func(n,me) if me else None
        if not f: r['own']='not found'; continue
        eq,refs=retail(a,f); r['own']='equal' if eq else 'DIFFERENT'
        hf=func(h,selfname(a,h,[hs]) or ''); old=dict((o,s) for o,s,t in (retail(a,hf)[1] if hf else ()))
        for o,s,t in refs:
            if s[:1]=='$' or s.startswith(('__real@','??_C@')): continue
            t=t if (t in BYT or t in ent) else t
            if t in WANT:
                (r['done'] if nn(s)==nn(WANT[t]) else r['left']).append((t,s))
            elif old.get(o)!=s: r['other'].append((t,old.get(o),s))
        for k in('done','left','other'): r[k]=sorted(set(r[k]),key=str)
        # copies: sections of HEAD against now, by symbol
        if v=='DIFF':
            q=lambda sm:{x[0]:(s[1],tuple(z[:2] for z in s[2])) for s in sm['secs'] if s[0].startswith('.text') for x in s[3] if x[0][:1]!='$'}
            A,B=q(h),q(n); r['copies']=dict(gone=sorted(set(A)-set(B)),new=sorted(set(B)-set(A)),changed=sorted(k for k in set(A)&set(B) if A[k]!=B[k]))
    return R
