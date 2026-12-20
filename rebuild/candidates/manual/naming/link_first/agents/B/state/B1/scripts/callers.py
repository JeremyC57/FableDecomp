import pickle,sys
X=pickle.load(open('xref.pkl','rb'))
ns={}
for l in open('ns/NAMES.tsv'):
    p=l.rstrip('\n').split('\t'); ns[p[0]]=p
for a in sys.argv[1:]:
    c=sorted(X.get(int(a,16),()))
    print(a, ' | '.join('%08x%s %s'%(s,'' if k==0xE8 else 'j',ns.get('%08x'%s,['','?'])[1][:90]) for s,k in c[:4]), ('(+%d)'%(len(c)-4) if len(c)>4 else ''))
