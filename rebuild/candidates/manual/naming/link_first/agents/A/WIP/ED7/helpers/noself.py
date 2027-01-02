"""noself.py : landed rows whose table name (self_symbols.tsv) their newest cached object does not define, the anonymous namespace's hash left out -> noself.tsv: row, table name, file, cache entry's age against the file, names the object defines"""
import pickle,os,collections,re
W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; D,cat,S1=pickle.load(open(O+'d.pkl','rb')); h=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
users=collections.Counter()
for l in open(W+'rebuild/oracles/reloc_bindings.tsv'): users[l.split('\t')[0]]+=1
out=[]; anon=0
for a in sorted(D):
    me=S1.get(a)
    if not me or me in D[a]: continue
    if h(me) in {h(x) for x in D[a]}: anon+=1; continue
    fn=[x for x in sorted(D[a]) if x[0] in '?_@' and not x.startswith(('??_C','__real','??_7','??_R'))]; out.append((a,me,cat[a],str(users[me]),' '.join(fn)))
open(O+'noself.tsv','w').write(''.join('\t'.join(q)+'\n' for q in out)); print('only the anonymous namespace number differs',anon,'| another name',len(out))
for a,me,s,u,fn in out: print(a,me[:75],'| bind',u,'|',fn[:95])
