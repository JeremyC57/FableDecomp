import pickle,os,collections,ct
S=os.environ['S']; R=S+'/research/RS2/work/'
d=pickle.load(open(R+'db.pkl','rb')); out=pickle.load(open(R+'base.pkl','rb'))
c=collections.Counter(); ex=collections.defaultdict(list); er=collections.Counter()
todo=collections.defaultdict(dict)
for t,x in d['tables'].items():
    for o,s in x['emit'].items():
        e,tb,fn=out[o]
        if e: er[e[0].split('error:')[1]+' '+o]+=1
        elif t not in tb: todo[o][t]=s
print(er)
for o in sorted(todo):
    e,tb,fn=ct.row(o,opt=['-femit-all-decls'])
    for t,s in todo[o].items():
        k='err' if e else 'none' if t not in tb else 'equal' if tb[t]==s else 'differs'
        c[k]+=1; ex[k].append((o,t,tb.get(t),s) if k=='differs' else (o,t))
print(c); [print(k,ex[k][:8]) for k in ex if k!='equal']
