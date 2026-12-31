"""mkpart.py PART(06A) MASTERSTAGE SEEDROWS.. : w/PART = the texts of the components of the seed rows (parts.py), only the headers they use; rows file; ADDR.tsv lines with kit C_ONE_PART (from keep/ED6/TABLE.tsv)."""
import sys,os,re,csv,subprocess,shutil,glob
S=os.environ['S'];W=os.environ['W'];part,ms=sys.argv[1:3]; seeds=set(sys.argv[3:]); K='C_ONE_'+part
o=subprocess.run(['python3',S+'/keep/ED6/parts.py',ms,'C_ONE_'+part[:2]],stdout=subprocess.PIPE,text=True,check=True).stdout
rows=set(); hd=set()
for l in o.splitlines():
    r=set(re.findall(r'\b([0-9a-f]{8}):',l))
    if r&seeds:
        if ' OPEN' in l: print('OPEN component',l[:160]); 
        rows|=r; hd|=set(re.findall(r'(\S+\.h)\b',l.split('|')[1]))
ex=S+'/keep/ED6/excl_'+part; rows-=set(open(ex).read().split()) if os.path.exists(ex) else set()
print('seeds outside the components (joined as they are)',seeds-rows); rows|=seeds

d='w/'+part; shutil.rmtree(d+'/rebuild',ignore_errors=True); os.makedirs(d,exist_ok=True)
have=[]
for p in sorted(glob.glob(ms+'/rebuild/src/compiled/*/*/*.cpp')):
    a=p[-12:-4]
    if a in rows: q=d+p[len(ms):]; os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(p,q); have.append(a)
for h in hd:
    q=d+'/rebuild/include/'+h; os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(ms+'/rebuild/include/'+h,q)
open(d+'/rows','w').write('\n'.join(sorted(rows))+'\n'); print(len(rows),'rows; without a text',rows-set(have),'headers',sorted(hd))
L=[l for l in open('ADDR.tsv') if l.rstrip('\n').split('\t')[-1]!=K]; n=0
CH=dict(l.rstrip('\n').split('\t')[:2] for l in open('choice.tsv') if '\t' in l)
for r in csv.reader(open(S+'/keep/ED6/TABLE.tsv'),delimiter='\t',quoting=3):
    if len(r)<10 or r[1]=='status' or r[2]!='C_ONE_'+part[:2]: continue
    rr=re.findall(r'[0-9a-f]{8}',r[9])
    if set(rr)&rows:
        n+=1; L.append('\t'.join((r[0],r[3],CH.get(r[0],r[4]),r[-1],r[8],' '.join(rr),'-','-','ready',K))+'\n')
seen={l.split('\t')[0] for l in L if l.rstrip('\n').split('\t')[-1]==K}
for l in open(S+'/keep/ED6/extra_addr.tsv'):
    q=l.rstrip('\n').split('\t')
    if set(q[5].split())&rows and q[0] not in seen: L.append('\t'.join(q[:6]+['-','-','ready',K])+'\n'); n+=1; seen.add(q[0])
for l in open('choice.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0] in rows and q[0] not in seen: L.append('\t'.join([q[0],'B',q[1],'own name of the row, see README','','%s'%q[0],'-','-','ready',K])+'\n'); n+=1
open('ADDR.tsv','w').writelines(L); print(n,'addresses')
