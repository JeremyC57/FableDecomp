"""mutsum.py STAGE OWNLIST KIT [table|line] : logs/changes.txt and the text for the README from STAGE/var_*.tsv"""
import sys,collections
st,ol,k=sys.argv[1:4]; form=sys.argv[4] if len(sys.argv)>4 else 'line'; X=lambda a:'0x'+a.upper(); T=[]; out=['One instruction of the row\'s own function changed at a time; the row\'s test against the changed object (row, offset, instruction, change, result).']
for l in open(ol):
    a=l.split()[0]; V=[x.rstrip('\n').split('\t') for x in open(st+'/var_%s.tsv'%a)]; r=sum(v[5].startswith('rej') for v in V); T.append((a,len(V),r,[v for v in V if not v[5].startswith('rej')])); out+=['']+['\t'.join([v[0]]+v[2:]) for v in V]
open('w/UN/%s/changes.txt'%k,'w').write('\n'.join(out)+'\n'); n=sum(t[1] for t in T); r=sum(t[2] for t in T); bad=[t for t in T if not t[2]]
print('rows without a rejected change:',[t[0] for t in bad]); [print('pass',t[0],v[2],v[3],'|',v[4],v[5]) for t in T for v in t[3]]
txt='\n'.join(['| Row | Changes | Rejected |','|---|---|---|']+['| %s | %d | %d |'%(X(a),m,q) for a,m,q,_ in T]) if form=='table' else '%d changes in %d rows, %d rejected.'%(n,len(T),r)
open('w/UN/%s/mut.txt'%k,'w').write(txt); print(txt)
