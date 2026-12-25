import sys,re
for f in sys.argv[1:]:
    t=open(f,errors='replace').read(); t=re.sub(r'/\*.*?\*/','',t,flags=re.S); leaf=re.search(r'Leaf: (\S+)',t)
    b='\n'.join(re.sub(r'\s*//.*','',l) for l in t.split('\n')); b=re.sub(r'\n\s*\n+','\n',b).strip()
    print('=====',f[-12:-4],leaf[1] if leaf else ''); print(b)
