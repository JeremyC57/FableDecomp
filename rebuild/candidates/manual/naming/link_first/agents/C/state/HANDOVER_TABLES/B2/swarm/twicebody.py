# twicebody.py KITINPUT TREE: templates with a BODY (template<> and template <class ..>, free and member functions) that stand in the texts of two or more rows of a kit.
# Key = the function's name (without std::, return type, conventions, arguments); "bodies N" = how many different texts of the body there are; * = HEAD's text of the row did not have it
import sys,glob,os,re,collections
I,T=sys.argv[1:3]; D=collections.defaultdict(list)
home={f[-12:-4]:f for f in glob.glob(T+'/rebuild/src/compiled/*/*/*.cpp')}
def close(t,i,a,b):
    d=0
    for j in range(i,len(t)):
        if t[j]==a:d+=1
        elif t[j]==b:
            d-=1
            if not d:return j
    return len(t)-1
def specs(t):
    t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S); out={}
    for m in re.finditer(r'\btemplate\s*<',t):
        if re.search(r'extern\s*$',t[:m.start()]):continue
        i=close(t,m.end()-1,'<','>')+1; e=re.search(r'[;{]',t[i:])
        if not e or t[i+e.start()]==';':continue
        b=i+e.start(); s=re.sub(r'__declspec\s*\([^)]*\)|__attribute__\s*\(\(.*?\)\)',' ',t[i:b]); s=re.sub(r'\((\w+)\)\s*\(',r'\1(',re.sub(r'\s+',' ',s)).strip()
        if '(' not in s or re.match(r'(class|struct|union)\b',s):continue
        n=re.search(r'(operator\s*(?:\(\)|[^\s(]+)|[~\w]+(?:<[^()]*>)?)\s*\(',s)
        n=n or re.search(r'(\w+)\s*[<(]',s)
        if not n:print('UNREAD',s[:200],file=sys.stderr);continue
        q=re.search(r'((?:\w+(?:<[^()]*>)?::)*)'+re.escape(n[1])+r'\s*[<(]',s); k=re.sub(r'\s+','',re.sub(r'\bstd::','',q[1]+n[1]))
        k=re.sub(r'<.*>$','',k) if not k.startswith('operator') else k
        out[k]=re.sub(r'\s+','',re.sub(r'\bstd::|\btypename\b','',t[b:close(t,b,'{','}')+1]))
    return out
for f in sorted(glob.glob(I+'/src/*.cpp')):
    a=os.path.basename(f)[:8]; k=specs(open(f,errors='replace').read()); h=specs(open(home[a],errors='replace').read()) if a in home else {}
    for s in k: D[s].append((a,s not in h,k[s]))
n=0
for s,v in sorted(D.items(),key=lambda x:-len(x[1])):
    if len(v)>1: n+=1; print('NEW' if any(b for _,b,_ in v) else 'as_at_HEAD',len(v),'bodies %d'%len({c for *_,c in v}),s[:110],' '.join(a+('*' if b else '') for a,b,_ in v[:12]),sep='\t')
print('templates in two or more rows',n)
