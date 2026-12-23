#!/usr/bin/env python3
"""test_rowdata.py <probe objects> <Fable.exe>: rowdata.py on good rows, a known wrong row, a missing object, a row at a wrong address and an empty list (run in the repo root).
The wrong row is a good row's object with one changed byte in a text."""
import os,re,shutil,subprocess,sys,tempfile
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,os.path.join(H,'..','..','link_first','gen'))
import lkcommon as L
OBJ,EXE=sys.argv[1:3]
def text_of(b):   # file offset of the first letter of a narrow text (??_C@_0) in the object, or None
    o=L.Obj(b)
    for s in o.syms.values():
        if s[0].startswith('??_C@_0') and s[1]>0 and len(o.data(s[1]))>4:
            d=bytes(o.data(s[1])); i=b.find(d); return i if i>=0 and b.count(d)==1 else None
rows=[]
for f in sorted(os.listdir(OBJ))[2000:]:
    b=open(f'{OBJ}/{f}','rb').read()
    if b'??_C@_0' in b and text_of(b) is not None: rows.append(f[:8])
    if len(rows)==60: break
t=tempfile.mkdtemp(); fails=0
def run(name,rs,want,see='',objs=None,files=()):
    global fails
    k=f'{t}/{name}'; os.makedirs(k+'/o'); open(k+'/rows.txt','w').write('\n'.join(rs)+'\n')
    for f,x in files: os.makedirs(os.path.dirname(f'{k}/{f}'),exist_ok=True); open(f'{k}/{f}','w').write(x)
    for r,p in (objs or {r:f'{OBJ}/{r}.obj' for r in rs}).items(): shutil.copy(p,f'{k}/o/{r}.obj')
    p=subprocess.run([sys.executable,'-I',H+'/rowdata.py',k,k+'/o','--exe',EXE],capture_output=True,text=True); ok=p.returncode==want and see in p.stdout
    fails+=not ok; print('ok  ' if ok else 'FAIL',name,p.returncode,p.stdout.strip().split('\n')[-1],p.stderr[-300:]); return p.stdout
good=[]
for r in rows:   # a text that the row's own function uses: the changed copy must be seen
    b=bytearray(open(f'{OBJ}/{r}.obj','rb').read()); b[text_of(bytes(b))]^=1; q=f'{t}/x_{r}.obj'; open(q,'wb').write(b)
    p=subprocess.run([sys.executable,'-I',H+'/../../link_first/gen/row_data.py',q,r,EXE],capture_output=True,text=True); a=subprocess.run([sys.executable,'-I',H+'/../../link_first/gen/row_data.py',f'{OBJ}/{r}.obj',r,EXE],capture_output=True,text=True)
    if p.returncode==1 and a.returncode==0: good.append(r)
    if len(good)==5: break
assert len(good)==5,'no rows to test with'
run('good',good,0,'5 rows read'); run('changed_text',good,1,'DIFFERS  '.strip()+' '+good[2],{**{r:f'{OBJ}/{r}.obj' for r in good},good[2]:f'{t}/x_{good[2]}.obj'})
run('missing_object',good+['00ffffff'],1,'NO OBJECT 00ffffff',{r:f'{OBJ}/{r}.obj' for r in good})
run('wrong_address',[good[0]],1,'NOT READ',{good[0]:f'{OBJ}/{good[1]}.obj'}); run('no_rows',[],1,'0 rows read',{})
H1=('stage/rebuild/include/engine/A.h','x'); OWN='address\tsymbol\n'   # an empty rows.txt passes for a header-only kit alone
run('header_only',[],0,'header-only kit',{},[H1,('ROWS.txt',''),('OWNERS.tsv',OWN)]); run('header_only_row_staged',[],1,'0 rows read',{},[H1,('stage/rebuild/src/compiled/00/40/A_00401000.cpp','x')])
run('header_only_row_listed',[],1,'0 rows read',{},[H1,('ROWS.txt','00401000\n')]); run('header_only_owner',[],1,'0 rows read',{},[H1,('OWNERS.tsv',OWN+'00401000\t?a@@YAXXZ\n')])
run('header_only_with_a_bad_row',['00ffffff'],1,'NO OBJECT 00ffffff',{good[0]:f'{OBJ}/{good[0]}.obj'},[H1])
shutil.rmtree(t); print('FAILED' if fails else 'PASS'); sys.exit(bool(fails))
