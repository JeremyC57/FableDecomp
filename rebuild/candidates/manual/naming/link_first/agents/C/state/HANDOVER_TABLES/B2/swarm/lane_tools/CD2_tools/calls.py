# calls.py OBJDIR NAMES.tsv: every call and address of a row's own function: the name in the object against the names that HEAD has for the address that Fable.exe uses there
import sys,struct,collections
sys.path[:0]=['SCRATCH/lanes/CD2/x5']; import fn
O='SCRATCH/lanes/CD2/tree/rebuild/oracles/'; B=collections.defaultdict(set)
for f,a,b in (('self_symbols.tsv',0,1),('reloc_bindings.tsv',1,0)):
    for l in open(O+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>max(a,b): B[q[a]].add(q[b])
NM=[l.rstrip('\n').split('\t') for l in open(sys.argv[2])]
for r,n in NM: B[r].add(n)
bad=0
for r,n in NM:
    d,R=fn.fn(f'{sys.argv[1]}/{r}.obj',n); v=int(r,16); e=fn.rd(v,len(d))
    for o,m,t in R:
        k=struct.unpack_from('<i',e,o)[0]; ad=struct.unpack_from('<i',d,o)[0]; a='%08x'%((k-ad+v+o+4 if t==20 else k-ad)&0xffffffff)
        if m[0] in '$_' or m.startswith('??_C'): continue
        if m not in B[a]: bad+=1; print(r,'+%x'%o,a,m[:110],'| HEAD',' / '.join(sorted(x[:110] for x in B[a])[:2]) or 'no name')
print('other names',bad)
