import sys,re,csv,os
W=os.environ['W']; names={}
for f in ('rebuild/oracles/self_symbols.tsv',):
    for l in open(f'{W}/{f}'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1 and re.fullmatch(r'[0-9a-f]{8}',p[0]): names.setdefault(p[0],p[1])
for l in open(f'{W}/rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1: names.setdefault(p[1],p[0])
for l in open(sys.argv[1]):
    l=l.rstrip('\n'); m=re.search(r'(call|jmp) 0x([0-9a-f]+)$',l)
    if m and m.group(1)=='call': l+='   ; '+names.get(m.group(2).zfill(8),'?')
    print(l)
