"""maylist.py ADDR..|FILE : is an address really in home_change.py's data (string or number constants), not only in a comment."""
import ast,sys,re,os
src=open(sys.argv[1],encoding='utf-8').read(); t=ast.parse(src); doc={id(n.body[0].value) for n in ast.walk(t) if isinstance(n,(ast.Module,ast.FunctionDef,ast.ClassDef)) and n.body and isinstance(n.body[0],ast.Expr)}
have=set()
for n in ast.walk(t):
    if isinstance(n,ast.Constant) and id(n) not in doc:
        if isinstance(n.value,str): have|={x.lower() for x in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b',n.value)}
        elif isinstance(n.value,int) and n.value>0x400000: have.add('%08x'%n.value)
q=[]
for a in sys.argv[2:]: q+=re.findall(r'\b([0-9a-f]{8})\b',open(a).read().lower()) if os.path.exists(a) else [a.lower()]
q=list(dict.fromkeys(q)); miss=[x for x in q if x not in have]
print('list',len(have),'asked',len(q),'missing',len(miss),' '.join(miss))
