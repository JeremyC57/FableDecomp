"""titles.py KIT|DIR [fix] : the title comment (first four lines) of a constructor row against the row's own symbol: parameter types of `C::C(...)`. KIT = stage and draft of the kit; DIR = r/KIT/e before the build (names from new_names.tsv or the Leaf line).
fix: the parameter list is written from the symbol."""
import sys,re,glob,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; fix=len(sys.argv)>2
F=glob.glob(S+'codex_review/kits/%s/stage/rebuild/src/compiled/*/*/*.cpp'%K); own={}
for l in open(S+'codex_review/kits/%s/SELF_SYMBOLS.tsv'%K):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: own[q[0]]=q[1]
def dem(x):
    r=subprocess.run(['llvm-undname','--no-calling-convention','--no-access-specifier','--no-return-type',x],capture_output=True,text=True).stdout.splitlines()
    return r[1] if len(r)>1 else ''
def split(s):
    o=[];d=0;c=''
    for ch in s:
        if ch in '<(': d+=1
        if ch in '>)': d-=1
        if ch==',' and not d: o.append(c.strip()); c=''
        else: c+=ch
    return o+([c.strip()] if c.strip() else [])
def norm(t):
    t=re.sub(r'\b(class|struct|enum|union) ','',t).strip(); t=re.sub(r'^(\w[\w:<>]*) const\b',r'const \1',t); t=re.sub(r'\s*([*&])\s*',r'\1 ',t).strip()
    m=re.match(r'^((?:const )?(?:unsigned )?[\w:]+(?:<.*>)?(?: ?[*&])*) *(\w+)?$',t); return (m[1].replace(' ','') if m and m[2] not in('long','int','char','short') else t.replace(' ',''))
def style(t):
    t=re.sub(r'\b(class|struct|enum|union) ','',t); t=re.sub(r'^([\w:<>]+) const\b',r'const \1',t); return re.sub(r' ([*&])',r'\1',t)
n=0
for p in sorted(F):
    a=p[-12:-4]; s=own.get(a,'')
    if not s.startswith('??0'): continue
    t=open(p,encoding='latin-1',newline='').read(); L4='\n'.join(t.split('\n')[:4]); m=re.search(r'(\b(\w+)::\2\()([^\n]*?)\)(?= --| :|$|\n|,| \(|;)',L4)
    if not m: continue
    d=dem(s); A=split(d[d.index('(')+1:d.rindex(')')]); A=[] if A==['void'] else A; B=split(m[3])
    e=lambda x: re.sub(r'\bconst\b','',norm(x) if '<' not in x else re.sub(r'\b(class|struct|enum|union) ','',x)).replace(' ','').replace('const','') if '<' in x else norm(x)   # a template's inner const is not compared
    if [e(x) for x in A]==[e(x) for x in B]: continue
    n+=1; new=', '.join(style(x) for x in A); print('TITLE',a,'(%s)'%m[3],'->','(%s)'%new)
    if fix:
        for q in (p,S+'lanes/CB2/r/%s/e/%s.cpp'%(K,a)):
            u=open(q,encoding='latin-1',newline='').read(); o=m[1]+m[3]+')'; assert u.count(o)>=1,q; open(q,'w',encoding='latin-1',newline='').write(u.replace(o,m[1]+new+')',1))
print('titles:',n)
