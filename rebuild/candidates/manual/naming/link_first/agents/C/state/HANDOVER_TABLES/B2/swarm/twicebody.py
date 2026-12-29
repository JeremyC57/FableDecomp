# twicebody.py KITINPUT TREE: explicit specializations and member templates with a BODY that stand in the texts of two or more rows of a kit; NEW = in at least one row HEAD's text did not have it
import sys,glob,os,re,collections
I,T=sys.argv[1:3]; D=collections.defaultdict(list)
home={f[-12:-4]:f for f in glob.glob(T+'/rebuild/src/compiled/*/*/*.cpp')}
def specs(t):
    t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S); out=set()
    for m in re.finditer(r'\btemplate\s*<[^>{;]*(?:<[^<>]*>[^>{;]*)*>\s*([^;{}]*?)\{',t):
        s=re.sub(r'\s+',' ',m[1]).strip()
        if '(' not in s or re.match(r'(class|struct)\b',s): continue
        s=re.split(r'\)\s*(const)?\s*:(?!:)',s)[0]; s=re.sub(r'\b(inline|FABLE_FORCEINLINE|__declspec\(noinline\)|FABLE_FASTCALL|__fastcall|typename|const)\b','',s); s=re.sub(r'\s+','',s); s=re.sub(r'(?<=[,(<])(std::|NUISystem::)','',s)
        s=re.sub(r'[&*]?\w+(?=[,)]|$)',lambda m:m[0] ,s); out.add(s.split('(')[0])
    return out
for f in sorted(glob.glob(I+'/src/*.cpp')):
    a=os.path.basename(f)[:8]; k=specs(open(f,errors='replace').read()); h=specs(open(home[a],errors='replace').read()) if a in home else set()
    for s in k: D[s].append((a,s not in h))
n=0
for s,v in sorted(D.items(),key=lambda x:-len(x[1])):
    if len(v)>1: n+=1; print('NEW' if any(b for _,b in v) else 'as_at_HEAD',len(v),s[:130],' '.join(a+('*' if b else '') for a,b in v[:9]),sep='\t')
print('bodies in two or more rows',n)
