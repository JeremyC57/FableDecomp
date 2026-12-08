# vtdump.py <vtable_va> [n]: retail vftable slots with bindings (self_symbols / reloc_bindings / landed Leaf) and PDB names (Ego_r / FableWin by address)
import sys,os,struct,glob,re
W=os.environ['W']
src=open(os.environ['A']+'/tools/vtgate2.py').read().split('bad=0\nfor o in')[0]
sys.argv=[sys.argv[0]]+sys.argv[1:]; argv=list(sys.argv)
exec(src)
va=int(argv[1],16); n=int(argv[2]) if len(argv)>2 else 80
pdbaddr={}
for f,k in ((W+'/ghidra_out/egor_pdb_names.tsv','R'),(W+'/ghidra_out/fablewin_pdb_names.tsv','F')):
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: pdbaddr.setdefault(q[0].lower().replace('0x','').zfill(8),[]).append(k+':'+q[1])
for k in range(n):
    x=struct.unpack('<I',rd(va+4*k,4))[0]
    if not (TXT[0]<=x<TXT[1]): print(k,'END',hex(x)); break
    a='%08x'%x; b=sorted(bound.get(a,set())|leaves(a))
    print(k,a,'|'.join(b)[:160],'||',' '.join(pdbaddr.get(a,[]))[:120])
