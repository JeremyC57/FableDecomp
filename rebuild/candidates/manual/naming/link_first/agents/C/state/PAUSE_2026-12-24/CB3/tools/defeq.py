# defeq.py SYMBOL ADDR ROW...: compiles the landed rows and compares their copy of SYMBOL (a text that the symbol starts with) with Fable.exe at ADDR
import os,sys,re,subprocess
a4=sys.argv[1:]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    f=l.rstrip('\n').split('\t')
    if len(f)>1 and re.fullmatch('[0-9a-f]{8}',f[1]): AD.setdefault(f[0],int(f[1],16))
for l in open('rebuild/oracles/self_symbols.tsv'):
    f=l.rstrip('\n').split('\t')
    if len(f)>1 and re.fullmatch('[0-9a-f]{8}',f[0]): AD.setdefault(f[1],int(f[0],16))
AD['??3@YAXPAX@Z']=0xbfe9bc
S,ad,*R=a4
for b in R:
    o=f'{L}/nv/f_{b}.obj'
    if not os.path.exists(o): subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[b]['Source'],o]+(ent[b].get('CompilerFlags') or '').split(),capture_output=True)
    n=g(o); print(b,os.path.basename(ent[b]['Source'])[:50],[(k[:60],exe(n[k],int(ad,16))[:170]) for k in n if k.startswith(S)])
