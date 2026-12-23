from base import *
from collections import Counter
def nameof(s):
    m=re.match(r'\?\?_([GE])(\w+)@',s)
    if m: return 'sdd',m.group(2)
    m=re.match(r'\?\?([01])(\w+|\?\$\w+)@',s)
    if m: return ('ctor' if m.group(1)=='0' else 'dtor'),m.group(2).replace('?$','')
    m=re.match(r'\?\?(\w)(.*)',s)
    if m and m.group(1)!='$': return 'op'+m.group(1),''
    m=re.match(r'\?(?:\?\$)?(\w+)@((?:\?\$)?\w+)?@',s)
    if m: return m.group(1),(m.group(2) or '').replace('?$','')
    return s,''
def main():
    an=tsv(ME+'/data/an1.tsv'); C=Counter(); H=Counter()
    for x in an:
        for u in x['users'].split(','):
            t=text(u); n,c=nameof(x['U'])
            tok={'ctor':c,'dtor':'~'+c,'sdd':c}.get(n,n)
            code=re.sub(r'//[^\n]*','',t)
            inn=tok in code; incs=re.findall(r'#\s*include\s*["<]([^">]+)',t)
            local=bool(re.search(r'\b(class|struct)\s+(?:__declspec\([^)]*\)\s+)?'+re.escape(c)+r'\b[^;{]*\{',code)) if c else False
            eng=[i for i in incs if i.startswith('engine/')]; stl=any('stl' in i.lower() or i in('vector','map','list','string','algorithm') for i in incs)
            k=('tok' if inn else 'notok','local' if local else 'nolocal','eng' if eng else '','stl' if stl else '')
            C[k]+=1
            for i in incs: H[i]+=1
    for k,v in C.most_common(): print(v,k)
    print(H.most_common(60))
if __name__=='__main__': main()
