import sys,re,os,subprocess
rows=sys.argv[1:]; sys.path.insert(0,os.environ['S']+'/research')
from _fo import *
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
b={}
for g,r in batches(rows): b.update(compile_batch(g,r,S+'/tmp_batch/c'))
for a in rows:
    f=f'{CACHE}/{a}.{key(a)}.tsv'; c=open(f).read(); o=S+'/tmp_batch/one.obj'
    fl=[x for x in ent[a].get('CompilerFlags','').split() if x not in ('/O2','/Oy','/W3')]
    subprocess.run([sys.executable,'-I',LT+'/c32x/fx/cc.py',SRC(a),o]+fl,capture_output=True)
    _,ys=coff(o); s=''.join(f'D\t{n}\n' for n in sorted({y['name'] for y in ys.values() if y['sec']>0 and y['cls'] in (2,3)}))+''.join(f'U\t{n}\n' for n in sorted({y['name'] for y in ys.values() if y['sec']==0 and y['cls']==2}))
    d=sorted(set(c.splitlines())^set(b[a].splitlines()))
    print(a,'single==batch',s==b[a],'cache==batch without A0x',sorted(map(NA,c.splitlines()))==sorted(map(NA,b[a].splitlines())),d[:4])
