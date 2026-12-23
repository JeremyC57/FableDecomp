"""edit.py ROOT : RS5 'variables: thin rows' of mine: the row includes the file that defines its variable and has no code of its own. Text = RS5 thin/<addr>.cpp with the Unit note moved in front of the Retail line"""
import csv,os,re,subprocess,sys
S=os.environ['S']; K=os.environ['KEEP']; csv.field_size_limit(10**9); root=sys.argv[1]; mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED1.txt') if l.strip()}; never=set(open(K+'/NEVER.txt').read().split())
skip=set(open(K+'/THIN_1/skip.txt').read().split()) if os.path.exists(K+'/THIN_1/skip.txt') else set(); R=[]; P=[]
for r in csv.DictReader(open(S+'/research/RS5/EDITS.tsv'),delimiter='\t',quoting=3):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',r['file_or_row'])
    if not m or r['group']!='variables: thin rows' or m[1] not in mine or m[1] in never|skip: continue
    a=m[1]; f=r['file_or_row']
    if subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',f]).returncode: print('changed since the snapshot',a); continue
    t=open(S+'/research/RS5/thin/%s.cpp'%a,encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n'); u=re.search(r'// Unit: Option S thin row of (0x\w+)[^\n]*\n',t); assert u,a
    t=t.replace(u[0],'',1); inc=re.search(r'#include "\.\./(src/compiled/[^"]+)"',t)[1]; h=u[1][2:].lower(); assert h in inc,a
    n='// Unit: Option S thin row (owner ruling 2026-11-24) of %s, whose file defines the variable and holds this function; it has no code of its own.\n'%u[1]
    i=t.find('// Retail:'); i=i if i>=0 else t.index('#include "../src'); t=t[:i]+n+t[i:]
    os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t); R.append(a); P.append((a,h))
f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_005eb3a0.cpp'],capture_output=True,text=True).stdout.split()[0]   # the home of 0x01229170 gets a full leaf line
if '005eb3a0' not in skip:
    t=open(root+'/'+f if os.path.exists(root+'/'+f) else f,encoding='utf-8',newline='').read(); o='// Leaf: GetTextWithNarrator'; assert t.count(o)==1; os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True)
    open(root+'/'+f,'w',encoding='utf-8',newline='').write(t.replace(o,'// Leaf: ?GetTextWithNarrator@CTCTavernGame@@QAE?AVCWideString@@K@Z')); R.append('005eb3a0')
open(K+'/THIN_1/rows.txt','w').write('\n'.join(R)+'\n'); open(K+'/THIN_1/homes.txt','w').write(''.join('%s %s\n'%x for x in P)); print(len(R),'rows')
