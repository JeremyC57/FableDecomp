"""buildall.py: resumable build of all engine copy rows + homes (variant head). Order: homes with most copies first, then their holders. Log tmp/build.log; failures tmp/fail.tsv"""
from rig import *
import time,shutil
R=rows(); R.sort(key=lambda r:-int(r[3])-int(r[4])); L=[]
for r in R:
    for a in [r[2]]+r[5].split():
        if a not in L: L.append(a)
g=open(ME+'/tmp/build.log','a'); F=open(ME+'/tmp/fail.tsv','a'); t=time.time(); k=0; sz=0
for i,a in enumerate(L):
    if os.path.exists(opath(a)): sz+=os.path.getsize(opath(a)); continue
    if a not in CAT: F.write(a+'\tNOCAT\n'); F.flush(); continue
    try: e=build(a)
    except Exception as x: e=repr(x)
    try: os.unlink(opath(a)[:-3]+'cpp')
    except OSError: pass
    if e: F.write(a+'\t'+re.sub(r'\s+',' ',e)[-400:]+'\n'); F.flush(); continue
    sz+=os.path.getsize(opath(a)); k+=1
    if k%50==0:
        g.write(f'{time.time()-t:.0f}s built {k} at {i+1}/{len(L)} size {sz/1e6:.0f} MB\n'); g.flush()
        if sz/(i+1)*len(L)>3e9 or shutil.disk_usage(ME).free<15e9: g.write('STOP size/disk\n'); g.close(); sys.exit(1)
g.write(f'DONE {time.time()-t:.0f}s built {k} of {len(L)} size {sz/1e6:.0f} MB\n')
