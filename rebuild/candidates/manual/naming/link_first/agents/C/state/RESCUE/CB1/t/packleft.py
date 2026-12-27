"""packleft.py FOLDER: rows of a draft folder that the packer of the build would leave out ("pick-any copy ... is new under its name", "second target"): copies in the drafts whose bytes differ from the home and
which HEAD's object of the same row does not have under that name, and hand lines whose address is no target in the row. Exit 1 when there is one. Run by mkkit.sh before anything is written."""
import os,sys,subprocess
sys.path.insert(0,os.environ['L']+'/t')
from neqx import read
F=sys.argv[1].rstrip('/'); L=os.environ['L']; rows=open(F+'/all.lst').read().split()
o=subprocess.run(['python3',F+'/copies.py']+rows,capture_output=True,text=True,stdin=subprocess.DEVNULL); bad=0
if o.returncode: print(o.stderr[-600:]); sys.exit(1)
for l in o.stdout.splitlines():
    if 'COPY DIFFERS' not in l: continue
    q=l.split(); a,n=q[0],q[3]
    if n.startswith('_$E'): continue   # initialisers of statics: a name per file
    p=F+'/obj_old/%s.obj'%a; old=False
    if os.path.exists(p):
        S,Y=read(p); old=any(y[0]==n and y[2]>0 for y in Y)
    if old: print('HEAD debt',l[:200])
    else: bad+=1; print('LEFT OUT',l[:200])
if os.path.exists(F+'/handrun.out'):
    h=subprocess.run(['python3',L+'/t/handtgt.py',F+'/handrun.out'],capture_output=True,text=True).stdout.splitlines()
    for l in h:
        if l.startswith('NOT A TARGET') and l.split()[3] in rows: bad+=1; print(l)
print('packleft %d rows, %d would be left out'%(len(rows),bad)); sys.exit(1 if bad else 0)
