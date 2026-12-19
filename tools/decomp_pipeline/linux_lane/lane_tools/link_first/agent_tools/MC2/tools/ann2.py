import sys,re,os,struct
W=os.environ['W']; names={}; slots={}
for l in open(f'{W}/rebuild/oracles/self_symbols.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch(r'[0-9a-f]{8}',p[0]): names.setdefault(p[0],p[1])
for l in open(f'{W}/rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1: names.setdefault(p[1],p[0])
for l in open(f'{W}/ghidra_out/cgsi_slots_aligned.tsv'):
    if l.startswith('#'): continue
    p=l.split('\t'); slots[int(p[0])*4]=p[2]
d=open(os.environ["FABLE_EXE"],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];ns=struct.unpack_from('<H',d,pe+6)[0];oh=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,pe+24+oh+i*40) for i in range(ns)]
def rs(va):
    r=va-0x400000
    for nm,vs,rva,rsz,rp in secs:
        if rva<=r<rva+vs:
            o=rp+r-rva; e=d.find(b'\0',o,o+120)
            s=d[o:e]
            if e>o and all(32<=c<127 for c in s): return s.decode()
for l in open(sys.argv[1]):
    l=l.rstrip('\n'); m=re.search(r'call 0x([0-9a-f]+)$',l)
    if m: l+='   ; '+names.get(m.group(1).zfill(8),'?')
    m=re.search(r'call dword ptr \[e[a-z]x \+ 0x([0-9a-f]+)\]',l)
    if m: l+='   ; slot '+slots.get(int(m.group(1),16),'?')
    m=re.search(r'(push|mov .*,) 0x([0-9a-f]{6,7})$',l)
    if m:
        s=rs(int(m.group(2),16))
        if s: l+='   ; "'+s+'"'
    print(l)
