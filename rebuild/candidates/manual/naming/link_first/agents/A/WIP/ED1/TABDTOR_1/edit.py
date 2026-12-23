"""edit.py [ROOT] : constructors of RS5 'own destructors' that RS2 also wants (class tables): RS2's finished text, with RS5's destructor patch on top where it is not already contained. Stops on a file changed since ef54e71a97."""
import csv,os,re,subprocess,glob,sys,collections
S=os.environ['S']; csv.field_size_limit(10**9); K=os.environ['KEEP']; root=sys.argv[1] if len(sys.argv)>1 else '.'; done=set()
for f in glob.glob(K+'/*/rows.txt'):
    if 'TABDTOR' not in f: done|=set(open(f).read().split())
mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED1.txt') if l.strip()}; SKIP=set(open(K+'/TABDTOR_1/skip.txt').read().split()) if os.path.exists(K+'/TABDTOR_1/skip.txt') else set(); r5={}; r2={}
for r in csv.DictReader(open(S+'/research/RS5/EDITS.tsv'),delimiter='\t',quoting=3):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',r['file_or_row'])
    if m and r['group']=='own destructors': r5[m[1]]=r
for r in csv.DictReader(open(S+'/research/RS2/EDITS.tsv'),delimiter='\t',quoting=3):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',r['file_or_row'])
    if m: r2.setdefault(m[1],[]).append(r)
rows=[]; how=collections.Counter(); note=[]
for a in sorted(r5):
    if a not in mine or a in done or a not in r2 or a in SKIP: continue
    f=r2[a][0]['file_or_row']; p=S+'/research/RS2/'+r2[a][0]['new']; old=subprocess.run(['git','show','ef54e71a97:'+f],capture_output=True).stdout
    if subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout!=old: note.append((a,'changed since snapshot')); continue
    d=root+'/'+f; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'wb').write(open(p,'rb').read()); D=S+'/research/RS5/'+r5[a]['ready_file']
    add=[l[1:].strip() for l in open(D,errors='replace') if l.startswith('+') and not l.startswith('+++')]; dt=set(re.findall(r'virtual (~\w+)\(',' '.join(add))); t=open(d,errors='replace').read()
    if subprocess.run(['patch','-s','--dry-run',d,D],capture_output=True).returncode==0 and not all('virtual '+x+'(' in t for x in dt): subprocess.run(['patch','-s','--no-backup-if-mismatch',d,D]); how['RS2 + RS5 patch']+=1
    elif dt and all('virtual '+x+'(' in t for x in dt): how['RS2 has the destructor']+=1
    else: how['LOOK']+=1; note.append((a,'merge',sorted(dt)))
    rows.append(a)
open(K+'/TABDTOR_1/rows64.txt','w').write('\n'.join(rows)+'\n'); print(len(rows),'rows',dict(how)); print(note)
