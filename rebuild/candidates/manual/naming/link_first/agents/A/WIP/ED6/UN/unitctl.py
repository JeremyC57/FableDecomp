"""unitctl.py : one sound group of the pilot with one fault planted at a time; the generator has to refuse it with the right rule"""
import sys,os; os.environ['LIB']='1'; FR='w/UN/o3'; sys.argv=['x','w/UN/ctl']; exec(open('w/J/unitgen.py').read().replace("SRC_=open('w/J/dbltab.py').read()","SRC_=open('w/J/dbltab.py').read().replace(\"for k,p in (\",\"for k,p in (('fresh','%s/%%s.obj'%%u),\")"%FR))
u,t='00d43320','00d43280 00d43340'; g=['','','','',u,'',u+' '+t]; a='00d43280'; b='00d43340'
def show(k,G=g): 
    r=judge(G); print(k.ljust(34),'refused: '+' | '.join(r[2])[:170] if r[2] else 'accepted','; flag lines',[x[0] for x in r[3]])
show('no fault')
x=LEAF[a]; LEAF[a]=LEAF['00cfbc00']; show('R1 function of another class'); LEAF[a]=x
k=next(k for k in O if x in O[k]); sv={q:O[q].get(x) for q in O}; [O[q].__setitem__(x,[('other.obj','q_other.hpp',1,1)]) for q in O if sv[q]]; show('R1 another original object'); [O[q].__setitem__(x,sv[q]) for q in O if sv[q]]
show('R2 unit that lacks a row function',['','','','',b,'',u+' '+t]) 
bp=OP[u]; d=bytearray(open(bp,'rb').read()); o=ob(u); c=o.code(own_(o,a))[0]; i=bytes(d).find(bytes(c[:12])); d[i+2]^=1; open('w/UN/ctl.obj','wb').write(d); OP[u]='w/UN/ctl.obj'; OB.clear(); show('R2 one bit of a function changed'); OP[u]=bp; OB.clear()
CAT[a]['Compiler']='qfe4035'; show('R3 another toolset'); CAT[a].pop('Compiler'); f=CAT[a].get('CompilerFlags'); CAT[a]['CompilerFlags']='/GR'; show('R3 another flag (a line, no refusal)'); CAT[a]['CompilerFlags']=f
c0=crt; crt=lambda p:'MSVCRT' if p==OP[u] else c0(p); show('R3 unit with /MD, row without'); crt=c0
S0=syms
def syms(p):
    r=S0(p); n=LEAF[a]
    if p==OP[a] and MODE=='sel': r[0][n]=(2,'.text')
    if p==OP[a] and MODE=='data': r[2].append(('.data',16,0))
    if p==OP[a] and MODE=='start': r[1].append(('_$E3','.text',0))
    if p==OP[a] and MODE=='lost': r[0]['?OnlyHere@@YAXXZ']=(2,'.text')
    return r
for MODE,k in (('sel','R4 pick-any here, strong in the unit'),('data','R5 data of its own'),('start','R5 a start-up function'),('lost','R5 the only object with a name')): show(k)
includers(a); INC[a]=['rebuild/src/compiled/00/cf/Funclet_00cf17ff.cpp']; MODE=''; show('R6 another row includes the file'); INC.pop(a)

# R7: retail's copies stay
n=next(x for x in goes(a) if x!=LEAF[a]); addresses(n); ADR[n]|={'004abe90','00cdedb1'}; show('R7 a name with two addresses goes'); ADR[n]-={'004abe90','00cdedb1'}
x=LEAF[b]; LEAF[b]=LEAF[a]; show('R7 two rows, one function in the unit'); LEAF[b]=x; show('no fault again')

# R8: one byte of another function of the unit changed (a pick-any copy, not a row)
f=next(x for x in sorted(o.fn) if x not in {own_(o,y) for y in (u,a,b)} and addresses(x) and len(o.code(x)[0])>8 and compare(o,x,sorted(addresses(x))[0])[0]=='equal'); c=o.code(f)[0]; d=bytearray(open(bp,'rb').read()); i=bytes(d).find(bytes(c[:6])); assert i>0 and bytes(d).count(bytes(c[:6]))<9; k=[j for j in range(len(d)) if bytes(d[j:j+len(c)])==bytes(c)]; assert k; d[k[0]+1]^=1; open('w/UN/ctl.obj','wb').write(d); OP[u]='w/UN/ctl.obj'; OB.clear(); show('R8 a copy in the unit changed'); OP[u]=bp; OB.clear()
