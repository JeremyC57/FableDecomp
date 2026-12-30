import re,os
NM=dict(l.rstrip('\n').split('\t') for l in open('names.tsv'))
for r in sorted(f[:8] for f in os.listdir('tests')):
    n=NM[r]; m=re.match(r'\?\?([01_])(G?)(\w+)@',n); w=m and (m[3] if m[1]!='1' else '~'+m[3]) or re.match(r'\?(\w+)@',n)[1]
    t=open(f'tests/{r}.cpp').read()
    hits=[]
    for i,l in enumerate(t.split('\n')):
        if l.startswith('//'): continue
        for k in re.finditer(r'(?<![\w])'+re.escape(w)+r'\s*\(',l): hits.append((i+1,l[max(0,k.start()-45):k.end()+25]))
    print('==',r,n[:60],w,len(hits))
    for h in hits: print('   ',h[0],'|',h[1])
