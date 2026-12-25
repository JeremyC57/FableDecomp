import sys,re
for f in sys.argv[1:]:
    t=open(f,errors='replace').read(); t=re.sub(r'/\*.*?\*/','',t,flags=re.S); leaf=re.search(r'Leaf: (\S+)',t)
    b='\n'.join(re.sub(r'\s*//.*','',l) for l in t.split('\n')); b=re.sub(r'\n\s*\n+','\n',b).strip()
    m=re.search(r'(?m)^(?!class|struct|#|template|\s|\}|extern|namespace|typedef|enum|static|inline).*\b(\w+)::~?\w+\(',b)
    print('=====',f[-12:-4],leaf[1] if leaf else ''); 
    if m:
        c=m[1]; k=re.search(r'(?ms)^(?:class|struct) %s\b[^;{]*\{.*?^\};'%c,b); print(re.sub(r'\n\s*',' ',k[0]) if k else '(no local class)'); print(b[m.start():])
    else: print(b[-900:])
