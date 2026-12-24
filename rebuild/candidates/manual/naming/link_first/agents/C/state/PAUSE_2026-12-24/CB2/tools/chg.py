"""chg.py CMPDIR ROW...: .text COMDATs whose bytes or relocations changed or are new, with sizes and the relocation lists (HEAD | new)"""
import sys,os; O=sys.argv[1]; R=sys.argv[2:]; sys.argv=[sys.argv[0],O]; sys.path.insert(0,os.environ['L']+'/tools')
import importlib; C=importlib.import_module('cmpcopies')
for a in R:
    H,Q=C.sect(f'{O}/{a}.head.obj'),C.sect(f'{O}/{a}.new.obj'); print('==',a)
    for k in sorted(set(H)|set(Q),key=str):
        if not k[1].startswith('.text') or H.get(k)==Q.get(k): continue
        n=k[2] if isinstance(k[2],str) else str(k[2][1] if isinstance(k[2],tuple) else k[2]); f=lambda D:(D[k][0],[(r[0],r[2][:70]) for r in D[k][4]]) if k in D else '-'
        print('  ',n[:110],'\n      H',f(H),'\n      N',f(Q))
