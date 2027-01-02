"""m5.py IN OUT : external names that stand at two or more addresses: is the code there the same? The linker gives all callers one body. Direct calls are followed (a call to A in one and B in the other counts as the same only when A and B are the same code again)"""
import sys; B=sys.argv[1:]; sys.argv=['x']; exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0].replace("A=sys.argv[1:]; ","")); import pickle,capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
D,REF,cn,rows=pickle.load(open(B[0]+'.def.pkl','rb')); SZ={}
for l in open(W+'rebuild/oracles/auto-re-candidates.tsv',encoding='latin1'):
    p=l.split('\t')
    if len(p)>2 and p[2].isdigit(): SZ[p[0].lower()]=int(p[2])
memo={}
def same(x,y,d=0):
    if x==y: return True
    k=(min(x,y),max(x,y))
    if k in memo: return memo[k]
    memo[k]=True      # a ring of calls
    a,b=int(x,16),int(y,16); n=SZ.get(x) or SZ.get(y) or 64
    if SZ.get(x,n)!=SZ.get(y,n): memo[k]=False; return False
    I,J=list(md.disasm(rd(a,n),a)),list(md.disasm(rd(b,n),b)); r=len(I)==len(J)
    for i,j in zip(I,J):
        if not r: break
        if i.mnemonic!=j.mnemonic or i.size!=j.size: r=False
        elif i.op_str!=j.op_str:
            if i.mnemonic in('call','jmp') and i.op_str[:2]==j.op_str[:2]=='0x':
                u,v=int(i.op_str,16),int(j.op_str,16); r=(u-a==v-b and 0<=u-a<n) or (d<6 and same('%08x'%u,'%08x'%v,d+1))
            elif i.mnemonic[0]=='j' and i.op_str[:2]==j.op_str[:2]=='0x': r=int(i.op_str,16)-a==int(j.op_str,16)-b
            else: r=False
    memo[k]=r; return r
L=[]; c=collections.Counter()
for n in set(REF)|set(D):
    H=[h for h in homes(n) if '00401000'<=h<'01209000']      # behind it stand the exception funclets, listed under the name of their function
    if len(H)<2 or re.match(r'_\$E\d+$|__ehhandler',n) or '?A0x' in n: continue
    G=[]
    for h in H:
        g=next((g for g in G if same(g[0],h)),None); g.append(h) if g else G.append([h])
    k='same code' if len(G)==1 else 'different code'; u='referred to' if REF.get(n) else 'by nobody'; c[k,u]+=1
    if len(G)>1: L.append((REF.get(n,0),len(G),' | '.join(' '.join(g) for g in G),' '.join(x[0]+':'+x[3] for x in D.get(n,())[:6]),n))
L.sort(key=lambda x:(-x[0],x[4])); open(B[1],'w',encoding='latin1').write('objects_that_refer_to_it\tkinds_of_code\taddresses\twho_defines_it\tname\n'+''.join('\t'.join(map(str,x))+'\n' for x in L)); print(c)
