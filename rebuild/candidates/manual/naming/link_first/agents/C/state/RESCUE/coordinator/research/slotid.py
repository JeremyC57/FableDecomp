import os,struct,re,glob,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; K=S+'/codex_review/kits/'+sys.argv[1]+'/stage/'
p=[os.path.join(r,f) for r,_,fs in os.walk(S+'/dl/game') for f in fs if f.lower()=='fable.exe'][0]
d=open(p,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[(d[o+40*i:o+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(va):
    for nm,vs,v,rs,rp in sec:
        if v<=va-0x400000<v+rs: return rp+va-0x400000-v
def u(va): return struct.unpack_from('<I',d,off(va))[0]
def cls(t):
    try: c=u(t-4); return d[off(u(c+12))+8:off(u(c+12))+90].split(b'\0')[0].decode(),u(c+4)
    except Exception: return None
rd=[s for s in sec if s[0]=='.rdata'][0]
pdb=open('ghidra_out/egor_obj_functions.tsv',errors='replace').read(),open('ghidra_out/fablewin_obj_functions.tsv',errors='replace').read()
for f in sorted(glob.glob(K+'rebuild/src/compiled/*/*/*.cpp')):
    t=open(f,encoding='latin1').read(); a=f[-12:-4]; va=int(a,16); pat=struct.pack('<I',va); locs=[]
    b=d[rd[4]:rd[4]+rd[3]]; i=b.find(pat)
    while i>=0:
        if i%4==0:
            x=0x400000+rd[2]+i; s=0
            while s<90 and not (cls(x-4*s) and cls(x-4*s)[0].startswith('.?A')): s+=1
            locs.append((hex(x-4*s),s,cls(x-4*s)))
        i=b.find(pat,i+1)
    m=re.search(r"slot (\d+) of (\w+)'s vftable( 0x[0-9A-Fa-f]+)?([^;]*)",t); lf=re.search(r'// Leaf: (\S+)',t); lf=lf.group(1) if lf else ''
    st='' 
    if m:
        h=[l for l in locs if l[1]==int(m.group(1)) and l[2][0]=='.?AV'+m.group(2)+'@@' and (not m.group(3) or l[0]==hex(int(m.group(3),16)))]
        st='OK' if h else 'WRONG'
        if 'no other' in m.group(4) and len(locs)!=1: st+=' OTHERS'
    print(a,st,m.group(0)[:110] if m else '-',locs if st!='OK' or 'inherited' in t else '', [lf in q for q in pdb])
