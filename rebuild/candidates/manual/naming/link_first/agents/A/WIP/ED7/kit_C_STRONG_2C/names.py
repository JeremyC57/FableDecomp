"""names.py : per row the head's leaf name and COMDAT selection in its own head object against the unit's"""
import sys,os; sys.argv=['order.py']; exec(open(os.environ['L']+'/kit_C_STRONG_2C/trial/order.py').read().split('for p in A:')[0])
import glob,re; K=os.environ['L']+'/kit_C_STRONG_2C/'; U=funcs(K+'o/unit.obj'); ua={}
for x in U:
    va=next((a for q,k,a in AD if k in x and q in x),0)
    if va: ua.setdefault(va,x)
W=os.environ['W']+'/'; SEL={1:'strong',2:'any',0:'-'}
for a in open(K+'rows.txt').read().split():
    f=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; leaf=re.search(r'(?m)^// Leaf: *(\S+)',open(f,encoding='latin1').read()); leaf=leaf[1] if leaf else '?'
    try: H=funcs(K+'headobj/%s.obj'%a)
    except FileNotFoundError: H={}
    u=ua.get(int(a,16),'NONE'); h=H.get(leaf); print(a,SEL.get(h[0],h[0]) if h else '?',SEL.get(U[u][0]) if u in U else '?','same' if leaf==u else 'NAME '+leaf+'  ->  '+u,C()[a].get('CompilerFlags','no field'),sep='\t')
