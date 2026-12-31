"""recheck.py: ADDR.tsv against the head, by names (setup.py runs it after every landing). Reads the tracker's record of the head (t/rec.json, naming_status.py), pairs.pkl (head) and names0.tsv (names at the head of the plan).
 one name at the head now            -> the address is done: line out, name of the head kept in dec.pkl and want.tsv
 the home has another name now, PDB  -> that name stays (nothing of the plan goes over it), rows counted again, its prepared texts are written again
 other changes                       -> rows counted again
 kind N (one name at two addresses)  -> only with a name in choice.tsv (address TAB name; says what the function does, no new _<address>); else kit `late` (ANSWERS.md 8)
Writes ADDR.tsv, KITS.tsv, kits/, dec.pkl, todo.pkl, want.tsv, changed.tsv and one line "changed since the plan: n"."""
from base import *
import json,hashlib
nn=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
Q=json.load(open(HERE+'t/rec.json')); HD=open(HERE+'ADDR.tsv').readline().rstrip('\n').split('\t'); A=rd(HERE+'ADDR.tsv'); D=pickle.load(open(HERE+'dec.pkl','rb')); T=pickle.load(open(HERE+'todo.pkl','rb'))
N0={r['address']:r for r in rd(HERE+'names0.tsv')}; TK={r['row']:r['kit'] for r in rd(HERE+'taken.tsv')}; CH={}
if os.path.exists(HERE+'choice.tsv'): CH=dict(l.rstrip('\n').split('\t')[:2] for l in open(HERE+'choice.tsv') if re.match('[0-9a-f]{8}\t',l))
B1=collections.defaultdict(lambda:collections.defaultdict(set))
for a,v in P.items():
    if '#' in a: continue
    for s,y in v: B1[y][s].add(a)
sh=lambda s:hashlib.sha1(s.encode()).hexdigest()[:12]; key=lambda q:sh(' '.join(sorted({nn(s) for s in q.get('names',())})))
new=[]; log=[]; c=collections.Counter(); W2={}; again=set(); own=lambda x:P.get(x+'#self') or Q[x].get('self_leaf','')
for r in A:
    x=r['address']; q=Q.get(x); w=r['name that stays']; k=r['kind']
    t_=[a for a in r['rows to change'].split() if a in TK]
    if t_ and k not in 'TL' and r['kit']!='-':                                     # rows that a running kit has taken since (taken.tsv)
        l=[a for a in r['rows to change'].split() if a not in TK]; r['rows to change']=' '.join(l) or '-'; r['evidence']=', '.join('%s goes with %s'%(a,TK[a]) for a in t_)+'; '+r['evidence']; c['taken']+=1
        if not l or x in TK: r['kit']='-'; r['state']='taken: '+TK[t_[0]]; new.append(r); continue
    if ' ' not in x and q and x not in N0 and k in 'ABCDE' and r['kit'] not in('-','late') and w!='-':  # not in names0.tsv: done when no row still binds or defines another name than the wanted one
        left=[a for a in r['rows to change'].split() if (a==x and own(x) and nn(own(x))!=nn(w)) or any(y==x and nn(s)!=nn(w) for s,y in P.get(a,()))]
        if not left and not (own(x) and nn(own(x))!=nn(w)) and {nn(n) for n in q.get('names',())}<={nn(w)} and q['status']!='standin' and not q['status'].startswith('split_'):
            c['n']+=1; c['done']+=1; W2[x]=w; log.append((x,'done (line newer than names0)',w,w)); continue
    if ' ' in x or not q or x not in N0: new.append(r); continue
    if key(q)!=N0[x]['names (sha1)']:
        c['n']+=1; s=own(x); one=len({nn(n) for n in q.get('names',())})==1
        if one and q['status']!='standin' and not q['status'].startswith('split_'):   # main, 31 Dec: out only when ALL binders of the address have the one name (tracker status not split_*)
            c['done']+=1; W2[x]=s or q['names'][0]; log.append((x,'done',W2[x],w)); continue
        if s and sh(nn(s))!=N0[x]['own'] and nn(s)!=nn(w) and nn(s)==nn(q.get('pdb_spelling') or '-'):
            c['name']+=1; W2[x]=w=s; r['name that stays']=s; r['evidence']='name of the PDB that the home has at the head now; '+r['evidence']; k=r['kind']='D' if k=='N' else k; again|=set(r['rows to change'].split()); log.append((x,'name of the head stays',s,r['names that go']))
        else: c['rows']+=1; log.append((x,'other bindings',s or '-',w))
        if k not in 'NTL':
            rs={a for n,v in B1[x].items() if nn(n)!=nn(w) for a in v}|({x} if s and nn(s)!=nn(w) else set()); rs-=set(TK)|set(r['rows with the old name in copies only'].split())
            r['names that go']=' | '.join(sorted({n for n in B1[x] if nn(n)!=nn(w)}|({s} if s and nn(s)!=nn(w) else set()))) or '-'; r['rows to change']=' '.join(sorted(rs)) or '-'
            if not rs: r['kind']='T'; r['state']='line'
    if k=='N' and r['state']!='list only':
        if x in CH: r['name that stays']=CH[x]; W2[x]=CH[x]
        else: r['kit']='late'; r['state']='late: a name that says what it does is needed'; c['N']+=1
    new.append(r)
K=rd(HERE+'KITS.tsv'); kh=open(HERE+'KITS.tsv').readline().rstrip('\n').split('\t')
GR={r['row']:int(r['grade']) for r in rd(HERE+('GRADES.tsv' if os.path.exists(HERE+'GRADES.tsv') else 'texts/GRADES.tsv'))}
for t in K:
    k=t['kit']; f=HERE+'kits/'+k
    if not os.path.exists(f+'.rows'): continue
    L=[r for r in new if r['kit']==k]; rs={a for r in L if r['kind']!='T' for a in r['rows to change'].split() if a!='-'}; old=set(open(f+'.rows').read().split()); w0=set(open(f+'.write').read().split()); g0=set(open(f+'.grade2').read().split())
    wr={a for a in rs if a in w0 or a not in old or a in again or GR.get(a) not in(1,2)}; c['rows out']+=len(old-rs); c['rows in']+=len(rs-old)
    for e,v in(('rows',rs),('write',wr),('grade2',(g0&rs)-wr)): open(f+'.'+e,'w').write(''.join(a+'\n' for a in sorted(v)))
    t.update({kh[4]:sum(r['kind']!='T' for r in L) if k!='C_ONE_01' else len(L),kh[5]:len(rs),kh[6]:len(rs-wr),kh[7]:len(wr),kh[8]:len(rs-wr-g0),kh[9]:len((g0&rs)-wr)})
o=open(HERE+'ADDR.tsv','w'); o.write('\t'.join(HD)+'\n'); o.writelines('\t'.join(r[h] or '' for h in HD)+'\n' for r in new); o.close()
o=open(HERE+'KITS.tsv','w'); o.write('\t'.join(kh)+'\n'); o.writelines('\t'.join(str(t[h]) for h in kh)+'\n' for t in K); o.close()
for r in new:
    if r['kit']=='late': W2.setdefault(r['address'],None)
live={r['address'] for r in new if r['kit']!='late'}
T=[t for t in T if t[0] not in W2]+[(x,a,n,W2[x]) for x in W2 if W2[x] and x in live for n in B1[x] if nn(n)!=nn(W2[x]) for a in B1[x][n]]+[(x,x,own(x),W2[x]) for x in W2 if W2[x] and x in live and own(x) and nn(own(x))!=nn(W2[x])]
pickle.dump(sorted(set(T)),open(HERE+'todo.pkl','wb'))
for x,w in W2.items():
    if w: D[x]=dict(right=w,why='',conf='')
pickle.dump(D,open(HERE+'dec.pkl','wb'))
wl=[l.rstrip('\n').split('\t') for l in open(HERE+'want.tsv')]; open(HERE+'want.tsv','w').writelines('\t'.join([q[0],W2.get(q[0]) or q[1]]+q[2:])+'\n' for q in wl)
open(HERE+'changed.tsv','w').write('address\twhat\tname at the head\tplan\n'+''.join('\t'.join(l)+'\n' for l in log))
print('changed since the plan: %d (done and out %d, name of the head stays %d, only bindings %d); rows out of the kits %d, into them %d; double names without an own name yet (late) %d; taken by running kits %d'%tuple(c[q] for q in('n','done','name','rows','rows out','rows in','N','taken')))
