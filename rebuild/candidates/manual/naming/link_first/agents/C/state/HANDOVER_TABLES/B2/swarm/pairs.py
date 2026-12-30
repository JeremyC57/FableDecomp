from an2 import *
import difflib
def cl(a,h,b):
    """b's text against a's: same / contains / clean / conflict"""
    if a==b:return 'same text'
    if a==h:return 'A leaves it as at HEAD'
    if b==h:return 'B text = HEAD (hand edit open or superseded)'
    with tempfile.TemporaryDirectory(dir=SW) as d:
        for n,t in(('a',a),('h',h),('b',b)):open(d+'/'+n,'w').write(t)
        r=subprocess.run(['git','merge-file','-p',d+'/a',d+'/h',d+'/b'],capture_output=True,text=True,errors='replace')
        if r.returncode==0:return 'contains A' if r.stdout==b else 'A contains B' if r.stdout==a else 'clean merge'
        return 'conflict %d'%r.returncode
import tempfile
def code(t):
    t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S);return re.sub(r'\s+',' ',t).strip()
P=C.OrderedDict();own=C.defaultdict(list)
for k in sorted(ALL,key=lambda k:POS[k]):
    if k in LANDED:continue
    for f in ED[k]:own[f].append(k)
for f,v in own.items():
    for i,a in enumerate(v):
        for b in v[i+1:]:
            if LANE[a] in '34' or LANE[b] in '34':P.setdefault((a,b),[]).append(f)
XT={'C_PERSISTCTX_2','C_STRPARSER_1','C_MESHCHUNK_1','C_CPPFORM_1','C_ONEFILE_3','C_BANKFILE_1'}
RES={}
for (a,b),fs in P.items():
    for f in sorted(fs):
        ta,tb,th=text(a,f) if a not in XT else None,text(b,f),head(f)
        if ta is None or tb is None or th is None:r='no text of '+('A' if ta is None else 'B' if tb is None else 'HEAD (new file)')
        else:
            r=cl(ta,th,tb)
            if r.startswith('conflict') and code(ta)==code(tb):r='conflict in comments only'
        RES[a,b,f]=r
if __name__=='__main__':
    for (a,b),fs in sorted(P.items(),key=lambda x:(POS[x[0][0]],POS[x[0][1]])):
        c=C.Counter(RES[a,b,f] for f in fs);print(a,'->',b,len(fs),dict(c),'needs' if b in NEED and a in NEED[b] else 'NOT in needs')
