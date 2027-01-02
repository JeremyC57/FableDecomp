"""m6.py IN OUT : names that code refers to and that no object of ours defines (a plain link would miss them): by kind, with the row at the address"""
import sys; B=sys.argv[1:]; sys.argv=['x']; exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0].replace("A=sys.argv[1:]; ","")); import pickle
D,REF,cn,rows=pickle.load(open(B[0]+'.def.pkl','rb')); DD=set(); WHO=collections.defaultdict(list)
for u,p in UN.items():
    if os.path.exists(p):
        o=Obj(p)
        for i,(n,v,sc,c) in o.sy.items():
            if c==2 and (sc!=0 or v): DD.add(ah(n))
            elif c==2 and sc==0 and not n.startswith('__imp_'): WHO[ah(n)].append(u)
LIB=set()
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[2]=='LIBRARY_MATCH': LIB.add(q[0].lower())
L=[]; c=collections.Counter()
for n,us in WHO.items():
    if n in DD or n not in REF: continue
    H=homes(n); f=[h for h in H if '00401000'<=h<'0122d000']; k='library function' if any(h in LIB for h in H) else 'function with an address' if f else 'data with an address' if H else 'no address'; c[k]+=1
    if k in('function with an address','no address'): L.append((k,' '.join(H) or '-',LEAF.get(f[0],'-') if f else '-',REF[n],' '.join(us[:5]),n))
L.sort(key=lambda x:(x[0],-x[3],x[5])); open(B[1],'w',encoding='latin1').write('kind\taddress\tname_of_the_row\tobjects\tfirst_five\tname\n'+''.join('\t'.join(map(str,x))+'\n' for x in L)); print(c)
