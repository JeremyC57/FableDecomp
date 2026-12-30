# residhits.py SYMBOL HITFILE KITDIR: proof for RESIDUAL_OK.tsv: every landed source outside the kit that spells SYMBOL is compiled; does its object define that name (the row's own function) or refer to it?
import os,sys,subprocess; a4=sys.argv[1:]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
sym,hf,kd=a4; mine={l.split('\t')[0] for l in open(kd+'/FILES.tsv')}; bad=0; word=sym.split('@')[0].strip('?')
print('symbol',sym); print('lines of reloc_bindings.tsv:',[l.rstrip() for l in open('rebuild/oracles/reloc_bindings.tsv') if l.startswith(sym+'\t')])
print('file\tobject\tdefines the name\trefers to the name in')
for f in open(hf).read().split():
    if f in mine: continue
    if f.startswith('rebuild/tests'):
        code=any(word in l.split('//')[0] for l in open(f,encoding='latin-1')); print(f,'test','-','in code' if code else 'comment only',sep='\t'); continue
    a=f[-12:-4]; o=f'{L}/nv/{a}.rh.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',f,o]+(ent[a].get('CompilerFlags') or '').split(),capture_output=True,text=True)
    if not os.path.exists(o): print(f,'COMPILE FAILED',(r.stdout+r.stderr)[-200:],sep='\t'); bad+=1; continue
    n=g(o); rf=[k for k,v in n.items() if any(x==sym for _,x,_ in v[1])]; print(f,'ok','own function 0x'+a.upper() if sym in n else 'no',rf or 'none',sep='\t'); bad+=bool(rf)
print('objects outside the kit that refer to the name:',bad)
