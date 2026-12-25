import os,sys,re,subprocess; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
P={'004c7000':'004c6fb0','004cb780':'004cb750','005d9f50':'005d8c90','006953c0':None,'006954d0':'00695480','00695540':'006954f0','006955b0':'00695560','006e1ad0':'00b0f310','007a6be0':'007a6650','00aab9a0':'00aab980','00aacf70':'00aacf40','00aad0d0':'00aad020'}
S={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open('rebuild/oracles/self_symbols.tsv')}
for a,c in P.items():
    if not c or c not in ent: print(a,c,'NO ROW'); continue
    o=f'{L}/nv/{c}.ct.obj'; r=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[c]['Source'],o]+(ent[c].get('CompilerFlags') or '').split(),capture_output=True,text=True)
    if not os.path.exists(o): print(a,c,'FAIL',r.stdout[-200:]); continue
    n=g(o); print(a,c,ent[c]['Source'].split('/')[-1],[(k,len(v[0]),[x for _,x,_ in v[1]][:3]) for k,v in n.items() if k.startswith(('??_G','??0','??1'))])
