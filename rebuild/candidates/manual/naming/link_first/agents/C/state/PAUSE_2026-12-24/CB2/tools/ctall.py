"""ctall.py CMPDIR ROWFILE RENFILE [PAIRS]: gate steps 4c and 4d (calltargets.py, rowdata.py) ahead of a build, on the .new.obj files of CMPDIR; every row, with the kit's names as SELF_SYMBOLS"""
import sys,os,subprocess,tempfile,shutil
D,RF,NF=sys.argv[1:4]; rows=[l.split()[0] for l in open(RF) if l.strip()]; ren=dict(l.strip().split('=',1) for l in open(NF) if '=' in l)
sf={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if l.count('\t')}
import glob,re
def leaf(a):
    m=re.search(r'^// Leaf: (\S+)',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read(),re.M); return m.group(1) if m else None
o=tempfile.mkdtemp(dir=os.environ['L'],prefix='ct_'); miss=[]
open(o+'/rows.txt','w').write('\n'.join(rows)+'\n')
with open(o+'/SELF_SYMBOLS.tsv','w') as f:
    for a in rows:
        n=ren.get(a) or sf.get(a) or leaf(a)
        if not n or not os.path.exists('%s/%s.new.obj'%(D,a)): miss.append(a); continue
        f.write('%s\t%s\n'%(a,n)); os.makedirs('%s/lv/%s/%s/%s'%(o,a[:2],a[2:4],a)); shutil.copy('%s/%s.new.obj'%(D,a),'%s/lv/%s/%s/%s/%s.obj'%(o,a[:2],a[2:4],a,a))
if miss: print('no object or name',*miss)
for t in('calltargets','rowdata'):
    r=subprocess.run(['python3','-I',os.environ['LT']+'/coordinator/kit/%s.py'%t,o,o,'--exe',os.environ['FABLE_EXE']],capture_output=True,text=True); 
    for l in (r.stdout+r.stderr).split('\n'):
        if re.match(r'BAD|DIFFERS|NOT READ|NO OBJECT|CALLT|ROWD|Trace|\w*Error|no binding',l): print(l[:260])
shutil.rmtree(o)
