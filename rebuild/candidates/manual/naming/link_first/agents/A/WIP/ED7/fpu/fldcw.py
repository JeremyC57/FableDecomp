"""fldcw.py : every instruction of Fable.exe's code sections that loads the x87 control word (fldcw, fldenv, frstor, fninit, fxrstor); functions by the row table"""
import os,struct,capstone,bisect,re
W=os.environ['W']; X=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',X,0x3c)[0]; n=struct.unpack_from('<H',X,e+6)[0]; s=e+24+struct.unpack_from('<H',X,e+20)[0]
S=[(X[s+40*i:s+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<4I',X,s+40*i+8)+(struct.unpack_from('<I',X,s+40*i+36)[0],) for i in range(n)]; print([(a,hex(0x400000+rv),hex(vs),hex(fl)) for a,vs,rv,rs,ro,fl in S])
starts=set(); 
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv',encoding='latin1'):
    try: starts.add(int(l[:8],16))
    except ValueError: pass
for m in re.finditer(r"Address = '([0-9a-f]{8})'",open(W+'/rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read()): starts.add(int(m[1],16))
st=sorted(starts); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); hit=[]; raw=0
for a,vs,rv,rs,ro,fl in S:
    if not fl&0x20000000: continue
    d=X[ro:ro+min(rs,vs)]; base=0x400000+rv
    for i in range(len(d)-2):
        b,m=d[i],d[i+1]
        k=None
        if b==0xd9 and m<0xc0 and (m>>3&7)==5: k='fldcw'
        elif b==0xd9 and m<0xc0 and (m>>3&7)==4: k='fldenv'
        elif b==0xdd and m<0xc0 and (m>>3&7)==4: k='frstor'
        elif b==0xdb and m==0xe3: k='fninit'
        elif b==0x0f and m==0xae and d[i+2]<0xc0 and (d[i+2]>>3&7)==1: k='fxrstor'
        if not k: continue
        raw+=1; va=base+i; j=bisect.bisect_right(st,va)-1; f=st[j] if j>=0 else None
        if f is None or va-f>0x8000: hit.append((va,k,None,'no function start before it')); continue
        p=f; o=f-base; ok=False
        for q in md.disasm(d[o:o+va-f+12],f):
            if q.address==va: ok=True; t=q.mnemonic+' '+q.op_str; break
            if q.address>va: break
        else: ok=None
        if ok: hit.append((va,k,f,t))
        elif ok is None: hit.append((va,k,f,'?? decoding stops before it'))
print(raw,'byte patterns;',len(hit),'kept')
for v,k,f,t in hit: print('%08x %s in %s %s'%(v,k,'%08x'%f if f else '-',t))
