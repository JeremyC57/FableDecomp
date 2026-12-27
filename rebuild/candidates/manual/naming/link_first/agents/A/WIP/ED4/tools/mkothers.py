"""mkothers.py KEEPFOLDER : others.md, from others2.py (all rows whose object binds another spelling), stale cache entries (identifier not in the row's text at HEAD) left out, with the holder of the claim"""
import sys,os,re,subprocess,collections,glob
E=os.environ['KEEP']+'/'+sys.argv[1]+'/'; T=os.environ['L']+'/tools/'
O=[l.split(' | ') for l in subprocess.run(['python3',T+'others2.py',sys.argv[1]],capture_output=True,text=True).stdout.split('\n') if l]
N={}
for l in open(E+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3: N.setdefault(q[3],q[2])
land={p[-12:-4]:p for p in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if p.endswith('.cpp')}
def text(a):
    t=open(land[a],encoding='utf-8',errors='replace').read()
    for q in re.findall(r'#include "\.\./src/compiled/([^"]+)"',t): t+=open('rebuild/src/compiled/'+q,encoding='utf-8',errors='replace').read()
    return '\n'.join(l for l in t.split('\n') if not l.lstrip().startswith('//'))
def ident(s):
    if s.startswith('??'): m=re.match(r'\?\?[0-9_A-Z](\?\$)?(\w+)@',s); return m[2] if m else ''
    return re.match(r'\??\??\$?(\w+)',s.lstrip('?'))[1]
def hold(a):
    c=subprocess.run(['python3',T+'claims3.py',a],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    m=re.search(r'\| ([ABC]) \| claimed',c); return m[1] if m else ('C' if 'ROWS.tsv' in c else 'free')
R=collections.OrderedDict()
for q in O:
    for a in re.findall(r'\b[0-9a-f]{8}\b',' '.join(q[2:]).replace('defined in','')):
        if a in land and re.search(r'\b%s\b'%re.escape(ident(q[1])),text(a)): R.setdefault(q[0],collections.OrderedDict())[a]=hold(a)
def u(n):
    o=subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]; o=re.sub(r'\b(public|private|protected): |__thiscall |__fastcall |__cdecl |\b(class|struct|enum|static) ','',o); return o if len(o)<100 else o[:97]+'...'
S=['## Per address: which rows still have another name after this kit?','Read from the object symbols of all landed rows, for every other spelling in the tables. "C" = claimed by or planned by C.','','| address | name | rows that still have another name |','|---|---|---|']
for t,r in R.items():
    by=collections.OrderedDict()
    for a,h in r.items(): by.setdefault(h,[]).append('0x'+a.upper())
    S.append('| 0x%s | `%s` | %s |'%(t.upper(),u(N[t]),'; '.join(' '.join(v)+' ('+h+')' for h,v in by.items())))
S+=['','The other addresses of the table have no other name left.']; open(E+'others.md','w').write('\n'.join(S)+'\n'); print(len(R),'addresses',sum(map(len,R.values())),'rows')
