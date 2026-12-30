"""fillme.py: README from readme.tpl and the logs"""
import re,collections,heads
L='SCRATCH/lanes/CB3/'; I=L+'in/C_NTEXT_1/'; rows=open(I+'rows.txt').read().split(); H={}
for l in open(I+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: H[q[0]]=q[1]
o=[]
for r in rows:
    t=open(I+'src/%s.cpp'%r,encoding='latin1').read(); n=re.match(r'// (.*?)(?: -- .*)?\n',t)[1]; b=H.get(r); o.append('| 0x%s | `%s` | %s |'%(r.upper(),n,'`%s`'%(b if len(b)<90 else b[:87]+'...') if b else 'own name as now; callees or classes change'))
s=open('readme.tpl').read()
R=lambda k,v: s.replace('@%s@'%k,v)
s=R('ROWS','\n'.join(o)); s=R('HEADERS',heads.table()); s=R('CATALOG',str(len(open(I+'CATALOG_EDITS.tsv').read().split('\n'))-2)); s=R('MANIFEST',str(len(open(I+'MANIFEST_RELABEL.tsv').read().split('\n'))-2))
X=__import__('json').load(open('facts.json'))
for k_,v_ in X.items(): s=R(k_,v_)
off=open('off.out').read(); hd=re.findall(r'== (\S+)\n.*?\n(\d+)\n.*?rows that differ: (\d+)',off,re.S); s=R('READERS','With the switches off no reader changes its preprocessed text: '+', '.join('%s rows see %s'%(format(int(n),','),h) if i==0 else '%s %s'%(format(int(n),','),h) for i,(h,n,d) in enumerate(sorted(hd,key=lambda x:-int(x[1]))))+'; %s differ (logs/readers.txt).'%('none' if all(d=='0' for _,_,d in hd) else 'SOME')) if len(hd)==28 else s
mv=[l.split('\t') for l in open('trk.out').read().split('\n') if l.count('\t')==2 and re.match('[0-9a-f]{8}\t',l)] if __import__('os').path.exists('trk.out') else []
if mv:
    c=collections.Counter(x[2] for x in mv); s=R('MOVES',str(len(mv))); s=R('MOVEKINDS',', '.join('%d to `%s`'%(n,k) for k,n in c.most_common())); open(I+'EXPECTED_ADD.tsv','w').write('\n'.join('\t'.join(x) for x in mv)+'\n')
for k in ('WAIT','PAIRS','COPIES','CONTROL','ERASECOPIES'):
    f='part_%s.md'%k
    if __import__('os').path.exists(f): s=R(k,open(f).read().rstrip('\n'))
open(L+'sh2/README_C_NTEXT_1.md','w').write(s); print('open marks:',re.findall(r'@[A-Z]+@',s))
