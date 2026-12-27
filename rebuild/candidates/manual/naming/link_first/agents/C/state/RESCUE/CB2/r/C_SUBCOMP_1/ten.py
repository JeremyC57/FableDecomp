"""ten.py : A's conditions for the ten VT_ACCEPT rows of C_SUBCOMP_1, measured on the trial objects (cc/head, cc/new, vt6): the tables that leave, the tables that stay, the own function, the used copies HEAD -> kit"""
import re,sys,subprocess
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SUBCOMP_1/'; G='??_7CPersistContext_TransferableVectorOfSubComponentsGenericType@@6B@'
T='00f26250 00f274d0 00f27680 00f27ea0 00f28610 00f334e0 00f33b90 00f34330 00f349f0 00f351f0'.split()
def tabs(f): return {m[1]:m[2].strip() for m in re.finditer(r'(?m)^(?:\S+\.obj )?(\?\?_7\S+)(.*)$',open(f).read())}
def cop(f):
    d={}
    for l in open(f):
        m=re.match(r'^(EQUAL)\s+(\S+)\s+(\S+)\s+(.*)$',l)
        q=l.rstrip('\n').split('\t')
        if m: d.setdefault(m[2],{})[m[3]]=('EQUAL','USED' in m[4])
        elif len(q)>5 and re.fullmatch('[0-9a-f]{8}',q[0]): d.setdefault(q[0],{})[q[-1]]=('DIFF','USED' in q[4])
    return d
H=cop(R+'cc/head.out'); N=cop(R+'cc/new.out'); TC=open(R+'thincheck.txt').read(); bad=0
for a in T:
    h=tabs(R+'vt6/head_%s.txt'%a); n=tabs(R+'vt6/now_%s.txt'%a); last=open(R+'vt6/now_%s.txt'%a).read().strip().split('\n')[-1]
    own=re.search(r'(?m)^EQUAL %s \S+\s+(\d+) bytes +(\d+) reloc'%a,TC); hu={k:v[0] for k,v in H.get(a,{}).items() if v[1]}; nu={k:v[0] for k,v in N.get(a,{}).items() if v[1]}
    worse=[k for k in nu if nu[k]!='EQUAL' and hu.get(k)!='DIFF']; gone=set(h)-set(n); ok=gone=={G} and last=='GATE2 OK' and own and not worse; bad+=not ok
    print('OK ' if ok else 'BAD',a,'gone',[g[:75] for g in gone],'| stay',[(k[4:90],v) for k,v in n.items()],'|',last,'| own',own and own[0][16:],'| used copies HEAD',len(hu),sum(v=='EQUAL' for v in hu.values()),'now',len(nu),sum(v=='EQUAL' for v in nu.values()),'lost',sorted(set(hu)-set(nu))[:4],'worse',worse)
print('TEN bad',bad)
