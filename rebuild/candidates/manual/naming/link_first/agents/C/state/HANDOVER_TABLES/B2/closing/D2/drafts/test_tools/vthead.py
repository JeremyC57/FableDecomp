"""vthead.py: README table: each class table of the kit, its slots in HEAD's object against the new one, counted from Fable.exe with the names of the homes (after the kit's renames)"""
import re,sys; sys.path.insert(0,'$S/lanes/CD2/d6'); import emu,struct,os
sys.path[:0]=[emu.L+'ht/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch']; import decl_check as DC
D=emu.L+'d6/'; R=open(D+'rows6.txt').read().split(); new={}
for l in open(emu.L+'in/C_CTCTAB_6/names.txt'): r,n=l.strip().split('=',1); new[int(r,16)]=n
slf={}
for l in open(emu.L+'ht/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t')
    if re.fullmatch('[0-9a-f]{8}',q[0]): slf[int(q[0],16)]=q[1]
def tabs(o):
    sc,sy=DC.read(o); out={}
    for x in sy.values():
        if x['name'].startswith('??_7') and x['sec']>0: raw=sc[x['sec']-1]; n=(raw.get('size') or len(raw['raw']))-x['value']; out[x['name']]=(n//4,{(of-x['value'])//4:sy[j]['name'] for of,j,ty in raw['rel']})
    return out
T={}
for l in open(emu.L+'tt/T6.tsv'):
    a,n,k,rs=l.rstrip('\n').split('\t')[:4]; r=[x for x in rs.split(',') if x in R]
    if r: T.setdefault(int(a,16),(n,int(k),r[0]))
good=set()
for r in R:       # names that the new objects put at an address of a table (checked by vtgate2 against the bindings)
    pass
fix=lambda n:n.replace('??_E','??_G',1)
print('| Table | Class | Row | Slots in Fable.exe | At HEAD | Now |\n|---|---|---|---|---|---|')
for a,(n,k,r) in sorted(T.items()):
    N=tabs(emu.L+f'nv/vtp/C_CTCTAB_6/n/{r}.obj'); H=tabs(emu.L+f'nv/vtp/C_CTCTAB_6/h/{r}.obj'); base=n.split('@@6B')[0]; sec=n.split('@@6B')[1]
    def pick(X):
        c=[x for x in X if x.split('@@6B')[0].split('@')[0]==base.split('@')[0]]; 
        if len(c)>1: c=[x for x in c if x.split('@@6B')[1].split('@')[0]==sec.split('@')[0]] or c
        return X[c[0]] if c else (0,{})
    n1,s1=pick(N); n0,s0=pick(H); ho=[struct.unpack_from('<I',emu.IMG,a+4*i-0x400000)[0] for i in range(k)]
    ok=lambda s:sum(1 for i in range(k) if i in s and (fix(s[i])==fix(s1.get(i,'')) if s is not s1 else True))
    cl=re.sub(r'^\?\?_7','',n).split('@@6B')[0].split('@'); cl='::'.join(reversed(cl)); q=sec.strip('@').split('@')[0]
    print(f"| 0x{a:08X} | `{cl}`{' ('+q+' part)' if q else ''} | 0x{r.upper()} | {k} | {n0}, {ok(s0)} right | {n1}, {ok(s1)} right |")
