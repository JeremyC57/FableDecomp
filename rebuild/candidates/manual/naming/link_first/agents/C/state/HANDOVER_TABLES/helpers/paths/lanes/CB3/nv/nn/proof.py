import os,sys,struct,collections,re
L=os.environ['L']; sys.path[:0]=[os.environ['LT']+'/pk_all']; import pk_all as P
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
PD=collections.defaultdict(set)
for k,f in (('Ego_r','egor_pdb_names.tsv'),('FableWin','fablewin_pdb_names.tsv'),('Ego_d','egod_carved_names.tsv')):
    for l in open('ghidra_out/'+f,errors='replace'):
        if l[0]!='#':
            for t in l.rstrip('\n').split('\t'):
                if t[:1]=='?': PD[t].add(k)
VT={};S0=collections.defaultdict(list)
for l in open('rebuild/manifest/rtti-vtables-full.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    if c[1]=='vtable_va': continue
    VT.setdefault(c[1],(c[0],c[5],c[4])); S0[c[3]].append((c[1],int(c[2]),c[5]))
B={}
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    c=l.rstrip('\n').split('\t')
    if len(c)>1: B.setdefault(c[1],[]).append((c[0],c[2] if len(c)>2 else ''))
# all E8 calls in .text
exe=open(os.environ['FABLE_EXE'],'rb').read(); 
pe=struct.unpack_from('<I',exe,60)[0]; n=struct.unpack_from('<H',exe,pe+6)[0]; op=struct.unpack_from('<H',exe,pe+20)[0]; calls=collections.defaultdict(list)
for i in range(n):
    h=pe+24+op+40*i; nm=exe[h:h+8].rstrip(b'\0'); vs,va,rs,rp=struct.unpack_from('<IIII',exe,h+8)
    if nm==b'.text':
        d=exe[rp:rp+rs]; base=0x400000+va
        for m in re.finditer(rb'[\xe8\xe9]',d):
            o=m.start()
            if o+5<=len(d):
                t=(base+o+5+struct.unpack_from('<i',d,o+1)[0])&0xffffffff; calls[t].append(base+o)
md=Cs(CS_ARCH_X86,CS_MODE_32); R=[l.rstrip('\n').split('\t') for l in open(L+'/out/noname_count.tsv')][1:]
W=collections.defaultdict(set)
for r in R:
    a,_,nm=r[1].partition(' ')
    if nm not in PD and r[2] in PD: W[(a,nm)].add(r[2])
    elif nm not in PD and not nm.startswith('?') : W[(a,nm)].add(r[2])
for (a,nm),new in sorted(W.items()):
    v=int(a,16); st=[]; ca=[]; code=bytes(P.rd(v,160))
    for x in md.disasm(code,v):
        m=re.match(r'dword ptr \[(\w+)(?: \+ 0x\w+|)\], (0x1[23]\w{5})$',x.op_str)
        if x.mnemonic=='mov' and m:
            t='%08x'%int(m[2],16); st.append(t+' '+(VT.get(t,('?','?'))[1]))
        if x.mnemonic in('call','jmp') and x.op_str.startswith('0x'): ca.append(x.op_str[2:])
        if x.mnemonic in('ret','jmp') or x.mnemonic=='int3': break
    dd=[]
    for c in calls[v]:
        for back in range(0,12):
            q='%08x'%(c-back)
            if q in S0 and any(s==0 for _,s,_ in S0[q]): dd.append(q+' slot0 of '+','.join(sorted({t+' '+d for t,s,d in S0[q] if s==0})[:6])); break
    print(a,nm,'\n   new:',[(x,sorted(PD.get(x,()))) for x in sorted(new)],'\n   stores:',st,'calls:',ca,'\n   callers:',len(calls[v]),['%08x'%c for c in calls[v][:6]],'\n   ??_G:',dd[:4],'\n   binders:',[(x[0][:80],x[1]) for x in B.get(a,[])][:6])
