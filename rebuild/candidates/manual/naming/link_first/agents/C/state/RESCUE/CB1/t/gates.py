"""gates.py HEADER REGEX: every code line of a header that matches, with the #if lines it stands under (ELSE = in the #else part)"""
import sys,re
st=[]
for i,l in enumerate(open(sys.argv[1],encoding='latin-1'),1):
    s=l.strip()
    if re.match(r'#\s*if',s): st.append(s[:110])
    elif re.match(r'#\s*else',s): st[-1]='ELSE '+st[-1]
    elif re.match(r'#\s*endif',s): st.pop()
    elif re.search(sys.argv[2],l) and not s.startswith('//'): print(i,s[:140],' <<',st[1:])
