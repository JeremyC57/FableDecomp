# tabclean.py DIR: drafts of tabmk.py: the class head's trailing comment back to the head line; double #define lines out; blank lines doubled by the merge out; local CTCBase -> engine/CTCBase.h
import os,glob,re,sys
idx={f[-12:-4]:f for f in glob.glob(os.environ['W']+'/rebuild/src/compiled/*/*/*.cpp')}; n=[0,0,0,0]
for p in sorted(glob.glob(sys.argv[1]+'/*.cpp')):
    t0=t=open(p).read(); h=open(idx[os.path.basename(p)[:8]],encoding='utf-8',errors='replace').read().replace('\r\n','\n')
    def f(m):
        c=m[4].strip(); a=''
        if c.startswith('public:'): a,c='public:\n',c[7:].strip()
        if not re.search(r'\{\s*(public:)?\s*'+re.escape(c),h): return m[0]
        n[0]+=1; return m[1]+'   '+c+'\n'+m[2]+m[3]+a
    t=re.sub(r'(\n(?:class|struct)[^\n]*\{)[ \t]*\n(// Virtual functions as retail[^\n]*\n)((?:(?!\};|class |struct )[^\n]*\n)*?)([ \t]*(?:public:)?[ \t]*//(?! Virtual)[^\n]*)\n',lambda m:f(m),t)
    seen=set(); o=[]
    for l in t.split('\n'):
        if l.startswith('#define FABLE_') and len(l.split())==2:
            if l in seen: n[1]+=1; continue
            seen.add(l)
        o.append(l)
    t='\n'.join(o)
    m=re.search(r'\n(?:class|struct) CTCBase \{.*?\n\};[^\n]*\n',t,re.S)
    if m:
        n[2]+=1; print('local CTCBase',os.path.basename(p)); t=t[:m.start()]+'\n#define FABLE_RETAIL_CTCBASE\n#include "engine/CTCBase.h"\n'+t[m.end():]; t=t.replace('#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCBASE\n','#define FABLE_RETAIL_CTCBASE\n')
    # a declared destructor that stood in the class before stays once
    if t!=t0: n[3]+=1; open(p,'w').write(t)
print('comments',n[0],'defines',n[1],'CTCBase',n[2],'files',n[3])
