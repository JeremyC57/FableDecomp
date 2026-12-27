# swof.py HEADER TEXT.. : the #if chain (switches) around each line of engine/HEADER that holds TEXT
import sys,re
t=open('/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/include/engine/'+sys.argv[1]+'.h',encoding='latin-1').read().split('\n')
for w in sys.argv[2:]:
    st=[]
    for i,l in enumerate(t,1):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l)
        if m:
            k=m[1]; x=(k+m[2]).split('//')[0].strip()[:150]
            if k in('ifdef','ifndef','if'): st.append(x)
            elif k in('elif','else'): st[-1]+=' | '+x
            else: st.pop()
        elif w in l and not l.strip().startswith('//'): print(i,l.strip()[:120],'<<',' ;; '.join(st[1:]))
