# existing.py <Class>...: in the repo header, which #ifdef macros enclose a ctor / Alloc / Update declaration of the class
import sys,os,re
W=os.environ['W']
for cls in sys.argv[1:]:
    t=open(f'{W}/rebuild/include/engine/{cls}.h').read().splitlines(); st=[]; hits=[]
    for i,l in enumerate(t):
        s=l.strip()
        if re.match(r'#\s*if',s): st.append(s)
        elif re.match(r'#\s*endif',s): st and st.pop()
        elif re.match(r'#\s*el',s) and st: st[-1]='ELSE:'+st[-1]
        for k,pat in (('ctor',r'(?<![\w~:])'+re.escape(cls)+r'\s*\(\s*\)\s*;'),('alloc',r'\bAlloc\s*\(\s*\)\s*;'),('update',r'virtual\s+void\s+Update\s*\(\s*\)\s*;')):
            if re.search(pat,l): hits.append(f'{k}@{i+1}['+' > '.join(x for x in st if 'FABLE_ENGINE' not in x)+']')
    print(cls,'\n   '+'\n   '.join(hits))
