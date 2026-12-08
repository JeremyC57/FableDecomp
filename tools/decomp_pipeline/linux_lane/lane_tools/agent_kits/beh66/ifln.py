# ifln.py <header> <line>...: the #if stack enclosing each line number
import sys
L=open(sys.argv[1]).read().split('\n')
for n in map(int,sys.argv[2:]):
    st=[]
    for i,l in enumerate(L[:n-1]):
        s=l.strip()
        if s.startswith('#if'): st.append(s[:90])
        elif s.startswith('#endif'): st.pop()
        elif s.startswith('#else') or s.startswith('#elif'): st[-1]=st[-1]+' |'+s[:40]
    print(n,' > '.join(x for x in st if 'FABLE_ENGINE_' not in x or '_H' not in x))
