"""sw.py HEADER REGEX: lines with their stack of #if"""
import sys,re
t=open('SCRATCH/lanes/CD2/x24/t/rebuild/include/'+('' if '/' in sys.argv[1] else 'engine/')+sys.argv[1]+'.h',errors='replace').read().split('\n'); st=[]
for i,l in enumerate(t,1):
    m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l)
    if m:
        k,c=m[1],m[2].split('//')[0].strip().replace('FABLE_RETAIL_','~')
        if k in('ifdef','ifndef','if'): st.append({'ifdef':'','ifndef':'!','if':''}[k]+c)
        elif k=='elif': st[-1]='!('+st[-1]+')&'+c
        elif k=='else': st[-1]='!('+st[-1]+')'
        else: st.pop()
    elif re.search(sys.argv[2],l.split('//')[0]): print(i,l.strip()[:150],'  <<',' & '.join(x[:90] for x in st if not x.startswith('!FABLE_ENGINE')))
