"""m4.py IN TAB OUTDIR : (1) addresses that our objects call by two or more external names, (2) which object's class table the link takes"""
import sys; B=sys.argv[1:]; sys.argv=['x']; exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0].replace("A=sys.argv[1:]; ","")); import pickle
D,REF,cn,rows=pickle.load(open(B[0]+'.def.pkl','rb')); TB,NA,tn=pickle.load(open(B[1]+'.tab.pkl','rb')); pos={l.strip():i for i,l in enumerate(open(W+'rebuild/oracles/link_order.txt'))}; P=lambda u:pos.get(u,10**9)
ad=collections.defaultdict(set)
for n in set(REF)|set(D):
    for h in homes(n):
        if n[:4]!='??_7' and '?A0x' not in n: ad[h].add('??_G'+n[4:] if n[:4]=='??_E' else n)
M=[]
for h,N_ in ad.items():
    if len(N_)<2 or not '00401000'<=h<'0122d000': continue
    r=sorted(((REF.get(n,0)+REF.get('??_E'+n[4:],0) if n[:4]=='??_G' else REF.get(n,0),len(D.get(n,())),n) for n in N_),reverse=True); k=sum(x[0]>0 for x in r); M.append((h,len(N_),k,LEAF.get(h,'-'),' ; '.join('%s [refers %d, defines %d]'%(n,a,b) for a,b,n in r)))
M.sort(key=lambda x:(-x[2],x[0])); open(B[2]+'/MULTI_NAMES.tsv','w',encoding='latin1').write('address\tnames\tnames_that_code_refers_to\tname_of_the_row\tall\n'+''.join('\t'.join(map(str,x))+'\n' for x in M)); print('addresses with two or more names in our objects',len(M),'; two or more of them referred to',sum(x[2]>1 for x in M))
bad=[]
for n,L in TB.items():
    f=min(L,key=lambda x:P(x[0])); 
    if any(x[2]!='right' for x in L): bad.append((f[2],f[1],f[0],len(L),sum(x[2]=='right' for x in L),' '.join(x[0] for x in L if x[2]=='faulty') or '-',n))
bad.sort(); open(B[2]+'/TABLES.tsv','w').write('state_of_the_table_the_link_takes\ttable\tfirst_object\tobjects\tright\tfaulty_objects\tname\n'+''.join('\t'.join(map(str,x))+'\n' for x in bad)); print('tables',len(TB),collections.Counter(min(L,key=lambda x:P(x[0]))[2] for L in TB.values()),[x for x in bad if x[5]!='-'])
