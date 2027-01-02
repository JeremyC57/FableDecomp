"""ev.py [ADDRESS...] : evidence for the addresses of ONE_NAME_TWO_ADDRESSES.txt, read from Fable.exe: code, direct callers (call, jmp, jcc), stored addresses, and the landed neighbours with the PDB object of their names"""
import os,re,sys,struct,bisect,collections; A=sys.argv[1:]; sys.argv=['x','x','x']; import capstone; W=os.environ['W'].rstrip('/')+'/'; d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; SE=[]
for i in range(ns):
    q=struct.unpack_from('<8sIIII',d,o+40*i); SE.append((q[0].rstrip(b'\0').decode(),0x400000+q[2],q[4],q[3],struct.unpack_from('<I',d,o+40*i+36)[0]))
def rd(a,n):
    for _,v,p,s,_c in SE:
        if v<=a<v+s: return d[p+a-v:p+a-v+n]
T=[s for s in SE if s[4]&0x20000000]; rel=collections.defaultdict(list); ab=collections.defaultdict(list)
L=[x for x in open(os.environ['S']+'/keep/A/ONE_NAME_TWO_ADDRESSES.txt').read().split('\n') if '[' in x]; N={}
for l in L:
    for a in re.findall(r"'([0-9a-f]{8})'",l): N[int(a,16)]=l.split(' [')[0]
want=[int(a,16) for a in A] or sorted(N); ws=set(want)
SS={}
for l in open(W+'rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); 
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): SS[int(q[0],16)]=q[1]
K=sorted(SS)
def home(a): i=bisect.bisect_right(K,a)-1; return K[i] if i>=0 else 0
for nm,v,p,s,c in T:
    b=d[p:p+s]
    for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',b):
        i=m.end()
        if i+4<=s:
            t=(v+i+4+struct.unpack_from('<i',b,i)[0])&0xffffffff
            if t in ws: rel[t].append((v+m.start(),{0xe8:'call',0xe9:'jmp'}.get(b[m.start()],'jcc')))
for nm,v,p,s,c in SE:
    b=d[p:p+s]
    for t in ws:
        x=struct.pack('<I',t); i=b.find(x)
        while i>=0: ab[t].append((nm,v+i)); i=b.find(x,i+1)
OB=collections.defaultdict(set)
for f,t in(('egor','E'),('fablewin','F')):
    for l in open(W+'ghidra_out/%s_obj_functions.tsv'%f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6: OB[q[6]].add(t+':'+q[0].split('\\')[-1])
if __name__=='__main__':
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
    for a in want:
        print('\n#### %08x  %s'%(a,N.get(a,SS.get(a,'')))); i=bisect.bisect_right(K,a); e=min(K[i] if i<len(K) else a+80,a+int(os.environ.get('MAXB','70')))
        for x in md.disasm(rd(a,e-a),a): 
            if x.mnemonic=='int3': break
            print('   %x %s %s %s'%(x.address,x.mnemonic,x.op_str,SS.get(int(x.op_str,16),'')[:70] if x.mnemonic in('call','jmp') and x.op_str.startswith('0x') else ''))
        print('  callers:',', '.join('%s %x in %08x %s'%(k,c,home(c),SS.get(home(c),'')[:50]) for c,k in rel[a][:6]),len(rel[a])); print('  stored:',', '.join('%s %x'%x for x in ab[a][:8]),len(ab[a])); i=bisect.bisect_left(K,a)
        for k in K[max(0,i-4):i+5]: print('   %s %08x %-90s %s'%('>' if k==a else ' ',k,SS[k][:90],' '.join(sorted(OB.get(SS[k],()))[:3])))
