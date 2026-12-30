"""sw.py HEADER REGEX : lines of rebuild/include/HEADER that match, with their enclosing switches; HEADER may be a class name (engine/X.h)"""
import sys,re,os
I='SCRATCH/wt_cb3_t/rebuild/include/'
h,rx=sys.argv[1:3]
for c in(h,'engine/'+h+'.h','engine/NUISystem_'+h+'.h','engine/NGraphicAppearance_'+h+'.h','stlport/'+h):
    if os.path.isfile(I+c): break
else: sys.exit('no '+h)
st=[]
for n,l in enumerate(open(I+c,encoding='latin1'),1):
    s=l.strip()
    if re.match(r'#\s*if',s): st.append(s.replace('#ifdef ','').replace('FABLE_RETAIL_','~'))
    elif re.match(r'#\s*else',s): st[-1]='ELSE('+st[-1]+')'
    elif re.match(r'#\s*elif',s): st[-1]='ELIF('+st[-1]+')'+s[5:].replace('FABLE_RETAIL_','~')
    elif re.match(r'#\s*endif',s): st.pop()
    elif re.search(rx,l): print('%s:%d'%(os.path.basename(c),n),s[:170],'  <<',' & '.join(x for x in st if '_H' not in x[-3:])[:260])
