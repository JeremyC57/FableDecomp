# lists.py : the logic of retire.py (prekit.ok) and twoname.py (TWONAME_OK.txt) of the other machine's go.sh, letter for letter in the judgement, fed with HAND.tsv of our kits; outside rows are not compiled with the kit's headers
import re,os,pickle,copy,sys,glob
S='SCRATCH/'; A=S+'lanes/CD2/nm24/ahead/'; H='SCRATCH/lanes/CD2/nm24/ov/t/rebuild/'; P_,_=pickle.load(open(A+'P.pkl','rb')); N=lambda s:s.replace('??_E','??_G',1)
S0={}; B0={}; RB=[l.rstrip('\n').split('\t') for l in open(H+'oracles/reloc_bindings.tsv',errors='replace')]
for l in open(H+'oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); len(q)>1 and S0.__setitem__(q[0],q[1])
for q in RB:
    if len(q)>2: B0.setdefault(q[1],{})[q[0]]={x for x in q[2].replace(',',' ').split()}
SRC={p[-12:-4]:p for p in glob.glob(H+'src/compiled/*/*/*.cpp')}; audit=[l for l in open(H+'oracles/reloc_audit.tsv',errors='replace')]
for kl in open(A+'kits.txt'):
    k,L,_=kl.split(); I=S+f'lanes/{L}/in/{k}/'; rows=set(open(I+'rows.txt').read().split()); ha=[l.split('\t')[:4] for l in open(I+'HAND.tsv').read().split('\n')[1:] if l]; ha=[(o,a,b,t if re.fullmatch('[0-9a-f]{8}',t) else o) for o,a,b,t in ha]
    # the thin rows of the kit's sources follow
    own={o:(a,b) for o,a,b,t in ha if t==o and a==(P_.get(o+'#self') or S0.get(o))}
    # retire.py
    fin={a:S0.get(a) for a in rows}; HL=[x for x in ha if x[3] in rows or int(x[3],16)>=0x122d000]; fin.update({t:n for o,_a,n,t in HL}); old={a:t for o,a,n,t in HL if a!=n}; bad={}; n=0
    for r,v in P_.items():
        if '#' in r or r in rows: continue
        for x,t in v:
            if t in fin:
                n+=1
                if fin[t] and x!=fin[t]: bad.setdefault((t,x),set()).add(r+' census')
            if x in old and t!=old[x]: bad.setdefault((old[x],x+' (bound to %s)'%t),set()).add(r+' census')
    for q in RB:
        if len(q)>2 and (q[1] in fin and fin[q[1]] and q[0]!=fin[q[1]] or q[0] in old and q[0]!=fin.get(old[q[0]])):
            o=[b for b in re.findall(r'[0-9a-f]{8}',q[2]) if b not in rows]
            if o: bad.setdefault((q[1],q[0]),set()).update(b+' binding' for b in o)
    A0=lambda s:re.sub('A0x[0-9a-f]{8}','A0x',s); hb={}; at={}
    print('=====',k,'homes',len(fin),'other names by rows outside',len(bad))
    for (t,x),r in sorted(bad.items()):
        x0=x.split(' (bound')[0]; new = not (t in B0 or 1) ; f=fin.get(t) or '?'
        head = 'HASH ONLY' if A0(x)==A0(f) else 'AT HEAD THE HOME HAD THIS NAME' if (t in own and own[t][0]==x) else 'fitted no home name at HEAD' if S0.get(t)!=x else 'HEAD'
        touched = t in own or any(z[3]==t for z in ha)
        print('  PREKIT',t,'touched' if touched else 'untouched',head,'\n     KIT',f[:150],'\n     ROWS',x[:190],'<-',*sorted(r)[:20])
    # twoname.py
    Z=dict(S0); B=copy.deepcopy(B0)
    for x,(o,nn) in own.items(): Z[x]=nn
    for r,o,nn,t in ha:
        b=B.setdefault(t,{})
        if o in b: b[o].discard(r); b[o] or b.pop(o)
        b.setdefault(nn,set()).add(r)
    m=0
    for t in sorted({q[3] for q in ha}|set(own)):
        if not Z.get(t) and t in SRC:
            q=re.search(r'(?m)^// Leaf:\s*(\?\S+)',open(SRC[t],errors='replace').read())
            if q: Z[t]=q[1]; S0.setdefault(t,q[1])
        new={q[2] for q in ha if q[3]==t}; h=Z.get(t); rest=set(B.get(t,{}))
        if h: bad={x for x in rest|new if N(x)!=N(h)}; hb={x for x in B0.get(t,{}) if N(x)!=N(S0.get(t,''))}
        else: bad=(rest|new) if len({N(x) for x in rest|new})>1 else set(); hb=set(B0.get(t,{})) if len({N(x) for x in B0.get(t,{})})>1 else set()
        fresh=(bad&new) or (t in own and bad)
        if bad and (bad-hb or fresh):
            m+=1; ho=all(A0(x)==A0(h or next(iter(bad))) for x in bad)
            print('  TWONAME','(hash of the unnamed namespace only)' if ho else '',' '.join(['TWO',k,t,'home','in the kit' if t in own else 'no row' if not h else 'outside',h or '-','| other:',str([(x,sorted(B.get(t,{}).get(x,()))) for x in sorted(bad)])]))
    print('  addresses with two names',m)
