"""hs.py HEADER REGEX.. : lines of a shared header that match, each with the #if stack above it"""
import sys,re,os
p=os.environ['W']+'/rebuild/include/'+sys.argv[1]; st=[]
R=re.compile('|'.join(sys.argv[2:]))
for i,l in enumerate(open(p,encoding='latin1').read().split('\n'),1):
    m=re.match(r'\s*#\s*(if\w*|elif|else|endif)\b\s*(.*)',l)
    if m:
        if m[1].startswith('if'): st.append({'ifdef':'','ifndef':'!'}.get(m[1],'?')+m[2].split('//')[0].strip().replace('FABLE_RETAIL_',''))
        elif m[1]=='endif': st and st.pop()
        else: st[-1]='else('+st[-1]+')' if m[1]=='else' else 'elif '+m[2]
    elif R.search(l) and not l.strip().startswith('//'): print(i,l.strip()[:170],'  [%s]'%' > '.join(st[1:] if st and st[0].endswith('_H') else st))
