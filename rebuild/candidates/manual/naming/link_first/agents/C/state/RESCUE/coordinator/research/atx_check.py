import os,struct,re,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; R='/home/user/FableDecomp'; K=S+'/codex_review/kits/C_ATEXIT_1/stage/'
p=[os.path.join(r,f) for r,_,fs in os.walk(S+'/dl/game') for f in fs if f.lower()=='fable.exe'][0]
d=open(p,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def at(va,k):
    for vs,v,rs,rp in sec:
        if v<=va-0x400000<v+rs: q=rp+va-0x400000-v; return d[q:q+k]
pdb={k:open(R+'/ghidra_out/'+k+'_obj_functions.tsv',errors='replace').read() for k in('egor','fablewin')}
rows=[l.strip() for l in open(S+'/codex_review/kits/C_ATEXIT_1/rows.txt') if l.strip()]
ok=0; bad=[]; dt={}
for a in rows:
    f=glob.glob(K+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(f,encoding='latin1').read(); va=int(a,16); B=[]
    inc=re.search(r'#include "\.\./src/compiled/([^"]+)"',t).group(1); it=open(R+'/rebuild/src/compiled/'+inc,encoding='latin1').read()
    if inc.count('/')!=2 or not os.path.exists(R+'/rebuild/src/compiled/'+inc): B.append('inc')
    code=[l for l in t.split('\n') if l.strip() and not l.startswith('//')]
    if len(code)!=1: B.append('code lines %d'%len(code))
    b=at(va,29)
    if va>=0x1228000:
        if b[0]!=0xb9 or b[5]!=0xe9: B.append('shape'); 
        var=struct.unpack_from('<I',b,1)[0]; tgt=(va+10+struct.unpack_from('<i',b,6)[0])&0xffffffff; dt[tgt]=dt.get(tgt,0)+1
        if '%08X'%var not in t.upper(): B.append('var addr %x'%var)
        m=re.search(r'10 bytes: ((?:[0-9a-f]{2} ?){10})',t)
        if m and bytes.fromhex(m.group(1).replace(' ',''))!=b[:10]: B.append('bytes text')
        if not m: B.append('no bytes text')
        q=re.search(r'initializer row 0x([0-9A-F]{8})',t); ini=int(q.group(1),16) if q else 0
        ib=at(ini,120) if ini else b''
        if struct.pack('<I',va) not in ib or struct.pack('<I',var) not in ib: B.append('initializer %x does not register it'%ini)
        w=(b'\xb9' if 0 else b'')
        nm=re.search(r"dynamic atexit destructor for '([^']+)''",t)
        if nm:
            for k in pdb:
                if "dynamic atexit destructor for '" not in pdb[k] or not re.search(r"dynamic atexit destructor for '[^\n]*\b"+re.escape(nm.group(1))+r"'",pdb[k]): B.append('no name in '+k)
        else: B.append('NO PDB NAME '+re.search(r'destructor of (\S+)',t).group(1))
        vn=re.search(r'destructor of (\S+)',t).group(1)
        if not re.search(r'\b_?'+re.escape(vn)+r'\b',it): B.append('var not in included file: '+vn)
    else:
        m=re.search(r'The definition: (.*)',t).group(1)
        if m.split('(')[0].split()[-1] not in it: B.append('def text')
        lit=re.search(r'"([^"]*)"',m).group(1); u=struct.unpack_from('<I',b,b.index(b'\x68')+1)
        vals=[struct.unpack_from('<I',b,i+1)[0] for i in range(24) if b[i]==0x68]
        if not any(at(v,len(lit)+1)==lit.encode()+b'\0' for v in vals if at(v,1)): B.append('literal')
    if B: bad.append((a,B))
    else: ok+=1
print(len(rows),'rows, ok',ok,{hex(k):v for k,v in dt.items()})
for x in bad: print(x)
