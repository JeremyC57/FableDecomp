# vtgate.py <obj> <class> <retail vftable hex>: gate for an emitted vftable COMDAT ??_7<class>@@6B@.
# Each slot's relocation symbol must be the spelling bound at the retail slot address: self_symbols / reloc_bindings, or the // Leaf: of
# a landed row at that address. Slot ??_E/??_G<class>: our ??_G COMDAT must be byte-equal (relocs masked) to retail at the slot address.
# Also: slot count = our COMDAT size/4; prints GATE OK / GATE BAD.
import sys,os,struct,glob,re
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline')
import reloc_identity as RI
o,C,rv=sys.argv[1],sys.argv[2],int(sys.argv[3],16)
W=os.environ['W']
secs,syms=RI.coff_read(o)
byname={v['name']:v for v in syms.values() if v['sec']>0}
vs='??_7%s@@6B@'%C
v=byname[vs]; sec=secs[v['sec']-1]
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
def rd(va,k):
    for i in range(ns):
        q=so+40*i; vsz,va_,rs,rp=struct.unpack_from('<IIII',E,q+8)
        if va_<=va-0x400000<va_+max(vsz,rs): return E[rp+va-0x400000-va_:rp+va-0x400000-va_+k]
bound={}
for f in ('rebuild/oracles/self_symbols.tsv',):
    for l in open(os.path.join(W,f)):
        q=l.rstrip('\n').split('\t'); bound.setdefault(q[0],set()).add(q[1])
for l in open(os.path.join(W,'rebuild/oracles/reloc_bindings.tsv')):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound.setdefault(q[1],set()).add(q[0])
def leaves(a):
    s=set()
    for f in glob.glob(f'{W}/rebuild/src/compiled/{a[0:2]}/{a[2:4]}/*_{a}.cpp'):
        m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read())
        if m: s.add(m.group(1))
    return s
rel=sec['relocs']   # {offset: symbol-name}? normalise
items=sorted(rel.items()) if isinstance(rel,dict) else sorted(rel)
nslot=len(sec['data'])//4
# relocs: dict offset -> sym (reloc_identity format); fall back
bad=0; out=[]
ret=struct.unpack('<%dI'%nslot,rd(rv,4*nslot))
for k in range(nslot):
    off=k*4
    s=rel[off] if isinstance(rel,dict) else None
    if isinstance(s,dict): s=s.get('sym') or s.get('name')
    if isinstance(s,(tuple,list)): s=s[-1]
    if isinstance(s,int): s=syms[s]['name']
    a='%08x'%ret[k]
    ok=False; why=''
    if s and (s.startswith('??_E%s@@'%C) or s.startswith('??_G%s@@'%C)):
        g=byname.get('??_G%s@@UAEPAXI@Z'%C)
        if g:
            gs=secs[g['sec']-1]; d=gs['data'][g.get('value',0):]
            r=rd(ret[k],len(d)); m=set()
            for ro in (gs['relocs'].keys() if isinstance(gs['relocs'],dict) else gs['relocs']): m.update(range(ro,ro+4))
            ok=all(i in m or d[i]==r[i] for i in range(len(d))); why='??_G bytes %s vs retail (%d)'%('EQ' if ok else 'NEQ',len(d))
        else: why='no ??_G COMDAT'
    else:
        exp=bound.get(a,set())|leaves(a); ok=s in exp; why='' if ok else 'want '+';'.join(sorted(exp))[:160]
        if not exp:
            G=W+'/ghidra_out/'; inp=[k for k,f in (('Ego_r',G+'egor_pdb_names.tsv'),('FableWin',G+'fablewin_pdb_names.tsv'),('Ego_d',G+'egod_carved_names.tsv')) if any(l.rstrip('\n').split('\t')[1 if k!='Ego_d' else 0]==s for l in open(f,errors='replace') if '\t' in l)]
            ok=bool(inp); why=('NOBIND slot target unlanded; spelling in '+'+'.join(inp)) if ok else 'unlanded and not in a PDB set'; out.append(f'{k} NOTE {a} {s} {why}') if ok else None
    bad+=not ok; out.append(f'{k} {"OK" if ok else "BAD"} {a} {s} {why}')
# retail vftable length: next slot after our count must not be a code pointer of this class (count check is by RTTI COL spacing; informational)
print('\n'.join(x for x in out if ' BAD ' in x or '??_G' in x or ' NOTE ' in x))
nx=struct.unpack('<I',rd(rv+4*nslot,4))[0]
txt=None
for i in range(ns):
    q=so+40*i
    if E[q:q+5]==b'.text': txt=(0x400000+struct.unpack_from('<I',E,q+12)[0],struct.unpack_from('<I',E,q+8)[0])
longer=txt and txt[0]<=nx<txt[0]+txt[1]
if longer: bad+=1; print('RETAIL_LONGER next dword %08x is code'%nx)
print('GATE', 'OK' if not bad else 'BAD', 'slots', nslot)
