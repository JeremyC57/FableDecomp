"""vtblock.py KDIR ADDR ["why no row can be named instead"]: one VT_QUESTION.md block per class table of ADDR's object, in main's format (BUILD_NOTES 18:10)"""
import sys,os,struct,re
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'; sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
D,a=sys.argv[1:3]; why=sys.argv[3] if len(sys.argv)>3 else 'TO BE WRITTEN'; O=B+D+'/out/'
adr={}; selfs={}
for f in(W+'rebuild/oracles/self_symbols.tsv',O+'SELF_SYMBOLS.tsv'):
    for l in open(f,encoding='utf-8'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: selfs[q[0]]=q[1]
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: adr.setdefault(q[0],set()).add(q[1])
for l in open(O+'TABLE_CHANGES.tsv'):
    q=l.split('\t')
    if q[0]=='add': adr.setdefault(q[1],set()).add(q[2])
import glob
def self_of(x):
    if selfs.get(x): return selfs[x]
    if x=='00bfea08': return '__purecall'
    g=glob.glob(W+'rebuild/src/compiled/%s/%s/*%s.cpp'%(x[:2],x[2:4],x))
    if not g: return 'no landed row'
    m=re.search(r'^// Leaf: (\S+)',open(g[0],encoding='utf-8',errors='replace').read(),re.M); return m[1] if m and '?' in m[1]+'' else 'landed, no decorated self ('+os.path.basename(g[0])+')'
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
SE=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(ns)]
def dw(va):
    for vs,v,rs,rp in SE:
        if v<=va-0x400000<v+rs: return struct.unpack_from('<I',E,rp+va-0x400000-v)[0]
def tabs(p):
    secs,syms=coff(p); t={}
    for x in syms.values():
        if x['name'].startswith('??_7') and x['sec']>0:
            s=secs[x['sec']-1]; t[x['name']]=[(o-x['value'],syms[i]['name']) for o,i,k in sorted(s['rel'])]
    return t
n=tabs(O+'_work/obj/%s.new.obj'%a); h=tabs(O+'_work/obj/%s.head.obj'%a)
v=lambda k:[l.strip() for l in open(B+D+'/vtacc/%s_%s.txt'%(k,a)) if not re.match(r'\s*\d+ OK ',l)]
text=b''
for t in sorted(set(n)|set(h)):
    ra=sorted(adr.get(t,())); print('### Table %s %s (object of 0x%s)\n'%(', '.join('0x'+x.upper() for x in ra) or 'address not bound',t,a.upper()))
    if t not in n: print('Only in HEAD\'s object.\n'); continue
    if t not in h: print('New in this object; HEAD\'s object has '+(', '.join(sorted(set(h)-set(n))) or 'no table')+'.\n')
    for x in ra:
        st=[]; 
        for vs,vv,rs,rp in SE[:1]:
            d=E[rp:rp+rs]; i=d.find(struct.pack('<I',int(x,16)))
            while i>=0: st.append('%08X'%(0x400000+vv+i)); i=d.find(struct.pack('<I',int(x,16)),i+1)
        print('Stored by code at '+(', '.join('0x'+s for s in st) or 'no direct reference')+'.\n')
    print('| Slot | Retail | Name in the kit | Name of the landed row | Equal |\n|---|---|---|---|---|')
    for i,(o,s) in enumerate(n[t]):
        r=['%08x'%dw(int(x,16)+o) for x in ra[:1]]; rs_=r[0] if r else '-'; w=self_of(rs_) if r else '-'
        print('| %d | 0x%s | `%s` | `%s` | %s |'%(o//4,rs_.upper(),s,w,'yes' if s==w or s.replace('??_E','??_G')==w else 'NO'))
    print()
print('Verdict at HEAD:\n\n'+''.join('    '+l+'\n' for l in v('h')),'\nVerdict now:\n\n'+''.join('    '+l+'\n' for l in v('n')),'\nWhy no row can be named instead: '+why+'\n',sep='')
