import sys,re
for a in sys.argv[1:]:
    t=open(a+'.cpp').read(); m=re.search(r'// Leaf: (.*)',t); L=[l for l in t.split('\n')]
    # last top-level definitions: print from last col-0 line that has '::' and '(' 
    st=[i for i,l in enumerate(L) if re.match(r'[A-Za-z#].*\w::[~\w]+(<.*>)?\(.*\)( const)?\s*(\{.*)?$',l) or re.match(r'\w.*__fastcall \w+\(.*\)\s*$',l)]
    print('===',a,m.group(1) if m else '?',len(L)); print('\n'.join(l[:190] for l in L if re.match(r'#',l)))
    i=st[0] if st else max(0,len(L)-30)
    print('\n'.join(l[:200] for l in L[i:]))
