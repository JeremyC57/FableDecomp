"""pdbacc.py KIT... : (main, 2026-12-24) every new name (own, callee, data) of a kit that is in none of the three PDB name sets: PDB names with the same function and class part
(everything up to the access and signature letters). Prints each new name for which there are such names (none can be equal), with them, and the count. Names come from pairs.tsv + ren.txt + data.tsv (compiled) or
R4's plan objects + in both cases self names."""
import sys,os,json,glob,csv,bisect,pickle
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; G='/home/user/FableDecomp/ghidra_out/'
def frag(s,i):
    c=s[i]
    if c.isdigit(): return i+1
    if s.startswith('?$',i):
        i=frag(s,i+2) if s[i+2]!='?' else oper(s,i+3)
        while s[i]!='@': i=targ(s,i)
        return i+1
    if c=='?':
        if s[i+1]=='A': return s.index('@',i)+1
        if s[i+1]=='?': return -10**9
        i+=1                                   # ?N? local scope: number then a nested name
        while s[i]!='?' : i+=1
        raise ValueError('local')
    return s.index('@',i)+1
def oper(s,i): return i+(2 if s[i]=='_' else 1)
def qual(s,i):
    while s[i]!='@': i=frag(s,i)
    return i+1
def num(s,i):
    if s[i]=='?': i+=1
    if s[i].isdigit(): return i+1
    return s.index('@',i)+1
def targ(s,i):
    if s[i]=='$':
        if s[i+1]=='0': return num(s,i+2)
        if s[i+1]=='1':
            if s[i+2]=='?': raise ValueError('symbol argument')
        if s[i+1]=='$': return typ(s,i+3)
        raise ValueError('arg')
    return typ(s,i)
def fn(s,i):                                   # calling convention, return, parameters, throw
    i+=1; i=i+1 if s[i]=='@' else typ(s,i)
    if s[i]=='X': i+=1
    else:
        while s[i] not in '@Z': i=typ(s,i)
        i+=1
    return i+1
def typ(s,i):
    c=s[i]
    if c.isdigit(): return i+1
    if c=='_': return i+2
    if c=='?': return typ(s,i+2)
    if c in 'PQRSAB':
        if s[i+1]=='6': return fn(s,i+2)
        if s[i+1]=='8': return fn(s,qual(s,i+2)+1)
        if s[i+1] in 'QRST': return typ(s,qual(s,i+2))
        return typ(s,i+2)
    if c in 'VUT': return qual(s,i+1)
    if c=='W': return qual(s,i+2)
    if c=='Y':
        i=num(s,i+1); return typ(s,num(s,i))   # one dimension
    return i+1
def cut(n):
    if n[0]!='?': return None
    try:
        if n[1]=='?': i=frag(n,1) if n[2]=='$' else oper(n,2)
        else: i=frag(n,1)
        return qual(n,i)
    except (ValueError,IndexError): return None
PDB=[]
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    PDB.append({t for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1] in '?_@'})
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import pdbraw   # the raw files: ghidra_out's lists leave publics out, and egod_carved_names.tsv holds only names that stand in neither of the other two (2026-12-27)
PDB=[p|set(pdbraw.pub(n)) for p,n in zip(PDB,pdbraw.N)]
ALL=sorted(set().union(*PDB)); sets=lambda n:''.join('RWD'[i] if n in s else '-' for i,s in enumerate(PDB))
if __name__=='__main__':
    P,_m=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))
    for K in sys.argv[1:]:
        R=f'{L}/r/{K}/'; N={}; src='pairs'
        if os.path.exists(R+'pairs.tsv'):
            for r in csv.reader(open(R+'pairs.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
                if len(r)>3 and r[1]!=r[2]: N.setdefault(r[2],set()).add((r[0],r[3]))
            for l in open(R+'ren.txt'): a,n=l.rstrip('\n').split('=',1); N.setdefault(n,set()).add((a,a))
            if os.path.exists(R+'data.tsv'):
                for l in open(R+'data.tsv'):
                    q=l.rstrip('\n').split('\t')
                    for t in q[1:]:
                        if t[:1]=='?': N.setdefault(t,set()).add((q[0],'data'))
        else: src='plan'
        for a in open(R+'all.txt').read().split() if src=='plan' else []:
            f=f'{S}/r2/R4/new/{a}.fin.json'
            if not os.path.exists(f): N.setdefault('',set()).add((a,a)); continue
            j=json.load(open(f)); old={n for n,t in P.get(a) or []}
            if j['new']!=P.get(a+'#self'): N.setdefault(j['new'],set()).add((a,a))
            for n,t in j['calls']:
              if n not in old: N.setdefault(n,set()).add((a,t))
        noplan=N.pop('',set()); h=out=bad=0
        for n in sorted(N):
            if sets(n)!='---': continue
            out+=1; c=cut(n)
            if c is None: bad+=n[0]=='?'; n[0]=='?' and print('NOT PARSED',n[:200]); continue
            p=n[:c]; i=bisect.bisect_left(ALL,p); M=[]
            while i<len(ALL) and ALL[i].startswith(p): M.append(ALL[i]); i+=1
            if M:
                h+=1; print('HIT',K,' '.join(sorted({a+'>'+t for a,t in N[n]})[:6]),len(N[n]),'\n   new',n[:260])
                for m in M[:6]: print('   pdb',sets(m),m[:260])
        print('==',K,src,'names',len(N),'in no PDB',out,'hits',h,'not parsed',bad,'rows without plan',len(noplan))
