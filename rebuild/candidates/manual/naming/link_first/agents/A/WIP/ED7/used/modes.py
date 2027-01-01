"""modes.py : source texts with a body of CPersistContext::Transfer<..> : which modes each body handles, and whether it takes a name"""
import os,re,glob,sys
W=os.environ.get('W','.').rstrip('/')+'/'; out=[]
M={'MODE_CLEAR':0,'MODE_SAVE_TEXT':4,'MODE_LOAD_TEXT':1,'MODE_LOAD_BINARY':2,'MODE_SAVE_BINARY':3,'MODE_BINARY_LOAD':2,'MODE_BINARY_SAVE':3}
def body(t,i):
    k=t.find('{',i); s=t.find(';',i)
    if k<0 or (0<=s<k): return None
    d=0
    for e in range(k,len(t)):
        d+=(t[e]=='{')-(t[e]=='}')
        if d==0: return t[k:e+1]
for p in sorted(glob.glob(W+'rebuild/src/compiled/*/*/*.cpp')):
    t=re.sub(r'//[^\n]*|/\*.*?\*/',lambda m:' ',open(p,errors='replace').read(),flags=re.S).replace('\\\n','\n')
    for m in re.finditer(r'\bTransfer\s*(<[^;{}()]*>)?\s*\(([^()]*)\)\s*(?=\{)',t):
        b=body(t,m.end()-0)
        if not b or 'CheckCRC' not in b: continue
        a=' '.join(m[2].split()); cs=set(re.findall(r'\bcase\s+(?:\w+::)*(\w+)\s*:',b)); n={str(M.get(c,c)) for c in cs}|set(re.findall(r'(?:Mode|m_mode|mode)\s*[!=]=\s*(?:\w+::)*(\w+)',b))
        out.append((p[-12:-4],'named' if 'char' in a else 'one',len([x for x in a.split(',')]),m[1] or '<T>',','.join(sorted(n)),'default' if re.search(r'\bdefault\s*:',b) else '',a[:90]))
for r in out: print(*r,sep='\t')
