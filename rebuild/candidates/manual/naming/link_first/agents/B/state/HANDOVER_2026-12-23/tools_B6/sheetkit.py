"""sheetkit.py KDIR GROUP... : KIT.tsv from the sheets' rows.tsv for the rows that have a source in KDIR/src; prints what needs a look."""
import csv,glob,sys,os,re
K=sys.argv[1]; G=sys.argv[2:]; A=[os.path.basename(f)[:-4] for f in sorted(glob.glob(K+'/src/*.cpp'))]; self_={}
for l in open('wt2/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t'); self_[q[0]]=q[1]
S={}; B={}; seen=set()
for g in G:
    for r in csv.reader(open('../sr/sheets/%s/rows.tsv'%g),delimiter='\t',quoting=csv.QUOTE_NONE):
        a=r[0]
        if a not in A: continue
        seen.add(a); ns=r[4].split(' ')[0]
        if ns not in ('same','-') and ns!=self_.get(a,r[3].split(' ')[0]): S[a]=ns; self_.setdefault(a,r[3].split(' ')[0])
        for p in re.split(r' ; | \|\| ',r[5]):
            if '->' not in p:
                if p.strip()!='-': print('ODD',a,p[:200])
                continue
            m=re.match(r'\s*([0-9a-f]{8}): (\S+) -> (\S+)',p); t,o,n=m.groups() if m else (lambda x:(x[3],x[1],x[2]))(re.match(r'\s*(\S+) -> (\S+) @([0-9a-f]{8})',p))
            B.setdefault((t,n),[]).append((a,o))
new=dict(self_); new.update(S)
for a,n in S.items(): print('SELF',a,self_[a][:80],'->',n[:90])
L=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']
for a,n in S.items(): L.append('\t'.join([a,'B6','self','self','hand_port',n,a,'']))
for (t,n),o in sorted(B.items()):
    if new.get(t)!=n: print('NOT SELF',t,new.get(t),n,[x[0] for x in o])
    L.append('\t'.join([t,'B6','binder','binder','hand_port',n,','.join(dict.fromkeys(x[0] for x in o)),'']))
open(K+'/KIT.tsv','w').write('\n'.join(L)+'\n'); print(len(L)-1,'lines; not in a sheet:',set(A)-seen)
print('no line:',[a for a in A if a not in S and not any(a==x[0] for o in B.values() for x in o)])
