"""selcheck.py HEADDIR NEWDIR ROW... : own function of each home: bytes and references equal between the two objects, its COMDAT selection in both, whether an implicit/extra strong definition came in,
and the class tables the new object holds that HEAD's did not. Prints only what is not 'same bytes, strong -> pick-any, nothing else new strong'."""
import os,sys
W=os.environ['W']; os.chdir(W); sys.path[:0]=['tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit']; import harmless_copy as HC
H,N,R=sys.argv[1],sys.argv[2],sys.argv[3:]; S_={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
def rd(p):
    o=HC.Obj(p); d=o.d; import struct; out={}
    for i,(n,v,sc,ty,cl) in o.sym.items():
        if cl==2 and 0<sc<=len(o.sec):
            s=o.sec[sc-1]; raw=bytearray(d[s[4]:s[4]+s[3]]) if s[4] else bytearray(s[3]); rel=[]
            for k in range(s[7]): a,si,t=struct.unpack_from('<IIH',d,s[5]+10*k); raw[a:a+4]=raw[a:a+4]; rel.append((a,HC.ANON.sub('?A0x0',o.sym[si][0]),t))
            out[HC.ANON.sub('?A0x0',n)]=(bytes(raw).rstrip(b'\xcc\x90'),tuple(rel),o.sel.get(sc,0),s[9]&0x20)
    return out
ok=0
for a in R:
    h,n=rd('%s/%s.obj'%(H,a)),rd('%s/%s.obj'%(N,a)); s=S_.get(a,''); m=[]
    if s not in h: c=[x for x in h if x in n and h[x][2]!=n[x][2]]; s=c[0] if len(c)==1 else s
    if s not in h or s not in n: print(a,'NO SELF',s[:80]); continue
    if h[s][:2]!=n[s][:2]: m.append('own function differs')
    if (h[s][2],n[s][2])!=(1,2): m.append('selection %d -> %d'%(h[s][2],n[s][2]))
    g=[x for x in n if x not in h]; st=[x for x in g if n[x][2]==1 and '?A0x0' not in x]
    if st: m.append('new strong: '+' '.join(x[:60] for x in st))
    ch=[x for x in h if x in n and x!=s and (h[x][0],h[x][1],h[x][2])!=(n[x][0],n[x][1],n[x][2])]
    if ch: m.append('others changed: '+' '.join(x[:60] for x in ch))
    gp=[x for x in g if n[x][2]!=1]
    if gp: m.append('gained: '+' '.join(x[:70] for x in gp[:6])+(' +%d'%(len(gp)-6) if len(gp)>6 else ''))
    ls=[x for x in h if x not in n]
    if ls: m.append('lost: '+' '.join(x[:60] for x in ls[:5]))
    if m: print(a,s[:60],'|',' ; '.join(m))
    else: ok+=1
print('plain:',ok,'of',len(R))
