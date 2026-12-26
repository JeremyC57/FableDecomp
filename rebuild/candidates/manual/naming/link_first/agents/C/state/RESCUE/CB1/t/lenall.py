# lenall.py KIT|OBJDIR… : length of every class table that the trial/built objects write, against Fable.exe by the rule of A's tablen.py
# (ends before the next word that is no .text address, a string, the next known table start, or the next address that a `mov [mem], imm32` stores). cwd = W.
import os,re,sys,struct,glob,csv
L=os.environ['L']; sys.path.insert(0,'tools/decomp_pipeline/crawl'); import rtti; FN=rtti._starts()
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[(d[o+40*k:o+40*k+8].rstrip(b'\0'),)+struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def rd(v):
    for _,vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs-3: return struct.unpack_from('<I',d,rp+v-va-0x400000)[0]
tx=[s for s in SEC if s[0]==b'.text'][0]; lo,hi=tx[2]+0x400000,tx[2]+0x400000+tx[1]; X=d[tx[4]:tx[4]+tx[3]]; ref=set()
for m in re.finditer(rb'\xc7(?:[\x00-\x03\x06\x07]|[\x40-\x43\x45-\x47].|\x44\x24.|\x04\x24|[\x80-\x83\x85-\x87]....|\x84\x24....)(?=(....))',X,re.S): ref.add(struct.unpack('<I',m[1])[0])
start=set(); name={}
for l in open('rebuild/manifest/rtti-vtables-full.tsv'):
    p=l.split('\t')
    if len(p)>2 and re.fullmatch('0[01][0-9a-f]{6}',p[1]): start.add(int(p[1],16))
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    p=l.split('\t')
    if p[0][:4]=='??_7' and re.fullmatch('0[01][0-9a-f]{6}',p[1].strip()): start.add(int(p[1],16)); name[p[0]]=int(p[1],16)
def length(a):
    k=0
    while True:
        v=a+4*k; w=rd(v)
        if w is None or not lo<=w<hi or rtti.ends_table(w,rd(v+4) or 0,FN) or (k and (v in start or v in ref)): return k
        k+=1
def tables(p):
    b=open(p,'rb').read(); ns=struct.unpack('<H',b[2:4])[0]; sp,m=struct.unpack('<II',b[8:16]); st=sp+m*18; i=0
    while i<m:
        e=b[sp+i*18:sp+i*18+18]; nm=e[:8]; nm=b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0')[0] if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0')
        v,s,t,c,a=struct.unpack('<IhHBB',e[8:])
        if nm[:4]==b'??_7' and s>0: yield nm.decode(),(struct.unpack('<I',b[20+(s-1)*40+16:20+(s-1)*40+20])[0]-v)//4
        i+=1+a
tabs={}
for f in [x for x in glob.glob(L+'/v12/*/tabs.tsv') if x.split('/')[-2] not in ('pk','pk1','pk6')]:   # these three hold old wrong addresses
    for l in open(f):
        p=l.split()
        if len(p)==2 and p[0][:4]=='??_7' and re.fullmatch('0[01][0-9a-f]{6}',p[1]): tabs[p[0]]=int(p[1],16)
start|=set(tabs.values())
for K in sys.argv[1:]:
    own=dict(name); own.update({k:v for k,v in tabs.items() if k not in name}); T={}
    fs=glob.glob(K+'/*.obj') if '/' in K else glob.glob(L+'/v12/kt/obj/%s/*.n.obj'%K)
    fs=[f for f in fs if not re.search(r'\.[tho]\.obj$',f)]
    for f in fs:
        for nm,k in tables(f): T.setdefault(nm,{}).setdefault(k,[]).append(os.path.basename(f)[:8])
    bad=noad=0
    for nm,V in sorted(T.items()):
        if nm not in own: noad+=1; print('NOADDR',K,nm,{k:len(v) for k,v in V.items()}); continue
        q=length(own[nm])
        for k,v in V.items():
            if k!=q: bad+=1; print('LENGTH',K,'%08x'%own[nm],nm,'Fable.exe',q,'object',k,' '.join(v[:6]))
    print('LENALL %s: %d objects, %d tables, %d of another length, %d without an address'%(K,len(fs),len(T),bad,noad))
