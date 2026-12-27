"""encl.py FILE LINE...: the open #if chain of a header line"""
import sys,re
t=open(sys.argv[1],encoding='latin-1').read().split('\n')
for n in map(int,sys.argv[2:]):
    st=[]
    for i,l in enumerate(t[:n-1],1):
        if re.match(r'\s*#\s*if',l): st.append([(i,l)])
        elif re.match(r'\s*#\s*(el|else)',l): st[-1].append((i,l))
        elif re.match(r'\s*#\s*endif',l): st.pop()
    print('--',n,t[n-1][:140]); [print('    '+' || '.join('%d %s'%(a,b.strip()[:150]) for a,b in x)) for x in st]
