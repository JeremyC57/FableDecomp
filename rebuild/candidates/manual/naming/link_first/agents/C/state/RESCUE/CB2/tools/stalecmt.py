"""stalecmt.py KIT : words in the comments of a kit's drafts (r/KIT/e) that were names in the row's own code at HEAD and stand neither in the new code nor in a header that it includes:
notes on local classes, members or helpers that are gone. Also phrases on local models. Prints row:line: words | text. Reads only."""
import sys,os,re,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; W=S+'wt_cb2_g/rebuild/'; K=sys.argv[1]; R=L+'r/%s/'%K
src={}
for a,s in re.findall(r"Address = '([0-9a-f]{8})'.*?Source = '([^']*)'",open(W+'build_candidates.ps1',encoding='utf-8-sig').read(),re.S): src.setdefault(a,s)
rd=lambda p: open(p,encoding='latin-1').read()
def split(t):
    com=[]; code=[]
    for i,l in enumerate(t.split('\n'),1):
        m=re.search(r'//.*',l); com.append((i,m[0] if m else '')); code.append(re.sub(r'//.*','',l))
    return com,'\n'.join(code)
cache={}
def hdr(n):
    if n in cache: return cache[n]
    cache[n]=set()
    for p in (R+'inc/'+n,W+'include/'+n,W+'src/compiled/'+n.replace('../src/compiled/','')):
        if os.path.exists(p):
            t=split(rd(p))[1]; w=set(re.findall(r'[A-Za-z_]\w+',t))
            for x in re.findall(r'#\s*include\s*"([^"]+)"',t): w|=hdr(x)
            cache[n]=w; break
    return cache[n]
P=re.compile(r'local (class|model|stand|struct|copy|layout|C[A-Z])|flatten|no (engine|shared) header|has no \w+ header|header debt|MakeOne|FirstUse|title|shared AI state-group model|stand-in (class|function|pair)|declared here',re.I)
new=[]; n=0
for a in open(R+'in.txt').read().split():
    p=R+'e/%s.cpp'%a
    if not os.path.exists(p): continue
    com,code=split(rd(p)); w=set(re.findall(r'[A-Za-z_]\w+',code))
    for x in re.findall(r'#\s*include\s*"([^"]+)"',code):
        if '/compiled/' in x:
            q=re.search(r'_([0-9a-f]{8})\.cpp',x); q=R+'e/%s.cpp'%q[1] if q else ''
            if os.path.exists(q):
                c2=split(rd(q))[1]; w|=set(re.findall(r'[A-Za-z_]\w+',c2))
                for y in re.findall(r'#\s*include\s*"([^"]+)"',c2): w|=hdr(y)
        w|=hdr(x)
    old=set()
    if a in src and os.path.exists(W+'src/compiled/'+src[a]): old=set(re.findall(r'[A-Za-z_]\w+',split(rd(W+'src/compiled/'+src[a]))[1]))
    skip={'the','this','is','of','with','and','return','call','slot','class','struct','row','Free'}
    for i,c in com:
        g=sorted(x for x in set(re.findall(r'[A-Za-z_]\w+',c)) if x in old and x not in w and x not in skip and (re.search(r'[A-Z_]',x[1:]) or re.search(r'\d',x)))
        if g or P.search(c): n+=1; print('%s:%d: %s | %s'%(a,i,' '.join(g[:6]),c[:int(sys.argv[2]) if len(sys.argv)>2 else 230]))
print('STALECMT',K,'lines',n)
