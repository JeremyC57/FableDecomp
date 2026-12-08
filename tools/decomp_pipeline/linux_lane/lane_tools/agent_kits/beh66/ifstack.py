# ifstack.py <header> <regex>: for the first line matching regex, print the enclosing #if stack and whether ctor/Alloc lines follow.
import sys,re
L=open(sys.argv[1]).read().split('\n'); st=[]
for i,l in enumerate(L,1):
    s=l.strip()
    if re.match(r'#\s*if',s): st.append(s)
    elif re.match(r'#\s*el',s) and st: st[-1]=st[-1]+' / '+s
    elif re.match(r'#\s*endif',s) and st: st.pop()
    if re.search(sys.argv[2],l): print(i,' > '.join(st) or '(none)'); break
