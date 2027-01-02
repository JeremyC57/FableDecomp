"""m7.py IN OUT : rows whose object spells the row's function otherwise than the tables (self_symbols, Leaf line), with who refers to either name"""
import sys; B=sys.argv[1:]; sys.argv=['x']; exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0].replace("A=sys.argv[1:]; ","")); import pickle
D,REF,cn,rows=pickle.load(open(B[0]+'.def.pkl','rb')); L=[]; c=collections.Counter()
for u,p in UN.items():
    if not os.path.exists(p): continue
    o=None
    for a in [u]+THIN[u]:
        f=LEAF.get(a)
        if not f: continue
        o=o or Obj(p)
        if f in o.fn: 
            if o.kind(f)=='static' and '?A0x' not in f: c['static: callers outside cannot reach it']+=1; L.append(('static',a,u,REF.get(f,0) if f not in D else 0,f,f))
            continue
        g=[x for x in o.fn if a in homes(x)] or [x for x in o.fn if o.kind(x)=='strong' and not homes(x) and len(o.code(x)[0])>=5 and compare(o,x,a)[0]!='differs']
        if not g: c['no function']+=1; continue
        k='library spelling' if f.lstrip('_')==g[0].lstrip('_').split('@')[0] or not f.startswith('?') else 'other name'; c[k]+=1; L.append((k,a,u,REF.get(f,0),f,g[0]))
L.sort(key=lambda x:(x[0],-x[3],x[1])); open(B[1],'w',encoding='latin1').write('kind\taddress\tunit\tobjects_that_refer_to_the_table_name\tname_in_the_tables\tname_in_the_object\n'+''.join('\t'.join(map(str,x))+'\n' for x in L)); print(c)
