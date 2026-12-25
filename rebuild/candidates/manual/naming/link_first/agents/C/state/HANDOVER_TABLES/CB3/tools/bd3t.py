import os,sys; L=os.environ['L']; sys.path.insert(0,L+'/tools'); s=open(L+'/tools/bd2t.py').read(); exec(s.split("if __name__")[0])
for a,p in(('004cb780','004c8cf0'),('005d9f50','005d8d50'),('007a6be0','007a69f0'),('004c7000','004c6fb0'),('006954d0','00695480'),('00695540','006954f0'),('006955b0','00695560'),('00aab9a0','00aab980'),('00aacf70','00aacf40'),('00aad0d0','00aad020')):
    q=f'{L}/nv/{a}.t.cpp'; o=q[:-3]+'obj'; os.path.exists(o) and os.remove(o); f=(ent[a].get('CompilerFlags') or '').split(); open(q,'w').write(f'#include "{os.environ["W"]}/rebuild/src/compiled/{ent[p]["Source"]}"\n')
    r=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',q,o]+f,capture_output=True,text=True)
    if not os.path.exists(o): print(a,(r.stdout+r.stderr)[-400:]); continue
    n=g(o); print(a,p,'flags',f,ent[p].get('CompilerFlags'),own(a) in n and exe(n[own(a)],int(a,16)),[k for k in n if k.startswith('??_G')])
