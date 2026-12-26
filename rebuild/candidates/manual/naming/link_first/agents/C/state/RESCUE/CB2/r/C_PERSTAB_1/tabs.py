import sys,struct,re,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_g/'
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(va):
    r=va-0x400000
    for vs,rva,rs,ro in SEC:
        if rva<=r<rva+max(vs,rs): return ro+r-rva if r-rva<rs else None
dw=lambda va: struct.unpack_from('<I',d,off(va))[0] if off(va) is not None else 0
def rtti(t):
    try:
        c=dw(t-4); td=dw(c+12); s=d[off(td)+8:off(td)+200].split(b'\0')[0].decode('latin-1'); return s if s.startswith('.?A') else '-'
    except Exception: return '-'
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}
def leaf(a):
    g=glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    if not g: return 'NO ROW'
    m=re.search(r'(?m)^// Leaf:\s*(\S+)',open(g[0],encoding='latin-1').read()); return (SS.get(a) or '')+' | '+(m[1] if m else '-')
for t in sys.argv[1:]:
    t=int(t,16); print('%08x'%t,rtti(t)[:150]); 
    for i in range(4 if '/v' in os.environ.get('M','') else 2): a='%08x'%dw(t+4*i); print('   ',i,a,leaf(a)[:330])
