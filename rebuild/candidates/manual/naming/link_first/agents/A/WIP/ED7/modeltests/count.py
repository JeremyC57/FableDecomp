"""count.py : by reading only -- which tests of landed rows can run the row's own code at all.
classes: INCLUDE  the test includes the row's source (or a unit that holds it): runs the row's text
         OBJECT   the test names the row's function (decorated name, or declares it without giving a body): links the row's object
         COPY     the test gives a body to a function of the row's name: a copy of the text, the row's object is never linked
         MODEL    neither: a host model under other names"""
import re,os,collections
W=os.environ['W']; cat=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read(); rows=[]
for m in re.finditer(r"Address = '([0-9a-f]{8})'(.*?)\n\s*\}",cat,re.S):
    s=re.search(r"\bSource = '([^']*)'",m[2]); t=re.search(r"TestSource = '([^']*)'",m[2]); rows.append((m[1],s and s[1],t and t[1]))
def strip(x): return re.sub(r'"(?:\\.|[^"\\\n])*"|//[^\n]*|/\*.*?\*/',lambda m:m[0] if m[0][0]=='"' else ' ',x,flags=re.S)
def body_after(x,i):           # i = index of '(' : is there a '{' after the matching ')' (past const / init list)?
    d=0
    for j in range(i,min(len(x),i+4000)):
        if x[j]=='(': d+=1
        elif x[j]==')':
            d-=1
            if d==0: break
    r=re.match(r'\s*(?:const)?\s*(?:throw\s*\(\s*\))?\s*(?::[^;{}]*)?\{',x[j+1:j+1500]); return bool(r)
out=[]; n=collections.Counter()
for a,s,t in rows:
    p=W+'/rebuild/tests/'+t if t else None
    if not p or not os.path.exists(p): out.append((a,'NO TEST FILE',t or '')); n['NO TEST FILE']+=1; continue
    raw=open(p,encoding='latin1').read(); x=strip(raw); sp=W+'/rebuild/src/compiled/'+s; src=open(sp,encoding='latin1').read() if os.path.exists(sp) else ''
    l=re.search(r'(?m)^//\s*Leaf:\s*(\S+)',src); leaf=l[1] if l else ''; inc=re.findall(r'(?m)^\s*#\s*include\s*["<]([^">]+)',raw)
    if any(a in i or 'src/compiled' in i or i.endswith(('.cpp','.inl')) for i in inc): c='INCLUDE'
    elif leaf.startswith('?') and leaf.split('@@')[0]+'@@' in x and len(leaf.split('@@')[0])>3: c='OBJECT'
    else:
        b=os.path.basename(s)[:-13]; nm=b.split('_')[-1] if '_' in b else b
        lm=re.match(r'\?(\w+)@',leaf); nm=lm[1] if lm else nm
        if leaf.startswith('??0') or leaf.startswith('??1'): nm=re.match(r'\?\?[01](\w+)@',leaf)[1] if re.match(r'\?\?[01](\w+)@',leaf) else nm
        uses=[m for m in re.finditer(r'(?<![\w])~?%s\s*\('%re.escape(nm),x)]
        if not uses: c='MODEL'
        elif any(body_after(x,m.end()-1) for m in uses): c='COPY'
        else: c='OBJECT'
    n[c]+=1; out.append((a,c,t))
open(os.environ['L']+'/modeltests/tests_by_kind.tsv','w').write('address\tkind\ttest\n'+''.join('\t'.join(r)+'\n' for r in out)); print(len(rows),dict(n))
import random; random.seed(3)
for k in ('MODEL','COPY','OBJECT','INCLUDE'): print(k,[r[0] for r in random.sample([r for r in out if r[1]==k],min(8,n[k]))])
