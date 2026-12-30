#!/usr/bin/env python3
"""layhdr.py KIT INPUT [REF] : lays the kit's shared headers on REF (default origin/FullDecomp-C): three-way merge of (text at the sha1 of BASE.tsv, found in git history; REF's text; the kit's text).
Writes INPUT/hdr_laid/, never INPUT/hdr. Proof per file: diff(REF, laid) has the same added and removed lines as diff(base, kit). Last line LAYHDR KIT moved N same N conflict N"""
import sys,os,glob,subprocess,hashlib,difflib,tempfile,collections
K,I=sys.argv[1:3]; R=sys.argv[3] if len(sys.argv)>3 else 'origin/FullDecomp-C'; os.chdir('/home/user/FableDecomp')
g=lambda *a:subprocess.run(['git',*a],capture_output=True); sh=lambda b:hashlib.sha1(b).hexdigest()
B=dict(l.split('\t')[:2] for l in open(I+'/BASE.tsv').read().split('\n') if '\t' in l); all_=g('ls-tree','-r','--name-only',R,'rebuild/include').stdout.decode().split()
O=I+'/hdr_laid'; os.makedirs(O,exist_ok=True); n=dict(moved=0,same=0,new=0,bad=0)
def lines(a,b): d=[l for l in difflib.ndiff(a.decode('latin1').splitlines(),b.decode('latin1').splitlines(),charjunk=None) if l[:2] in('+ ','- ')] if len(a)<1 else None; return d
def pm(a,b):
    A,B_=collections.Counter(a.splitlines()),collections.Counter(b.splitlines()); return A-B_,B_-A
for f in sorted(glob.glob(I+'/hdr/*')):
    h=os.path.basename(f); key=next((k for k in B if k.endswith('/'+h)),None); P=[key.lstrip('/')] if key else [p for p in all_ if p.endswith('/'+h)]
    kit=open(f,'rb').read().replace(b'\r\n',b'\n')
    if len(P)!=1 or P[0] not in all_: print('NEW ' if not P or P[0] not in all_ else 'TWO ',h,P); open(O+'/'+h,'wb').write(kit); n['new']+=1; continue
    now=g('show',R+':'+P[0]).stdout; want=B.get(key) if key else None; base=None
    if want in(sh(now),sh(now.replace(b'\n',b'\r\n'))): open(O+'/'+h,'wb').write(kit); n['same']+=1; continue
    for c in g('log','--format=%H','-n','60',R,'--',P[0]).stdout.decode().split():
        t=g('show',c+':'+P[0]).stdout
        if want in(sh(t),sh(t.replace(b'\n',b'\r\n'))): base=t; break
    if base is None: print('NOBASE',h,want); n['bad']+=1; continue
    base,now=base.replace(b'\r\n',b'\n'),now.replace(b'\r\n',b'\n'); d=tempfile.mkdtemp()
    for x,b in(('a',now),('o',base),('b',kit)): open(d+'/'+x,'wb').write(b)
    r=g('merge-file','-p',d+'/a',d+'/o',d+'/b'); subprocess.run(['rm','-rf',d])
    if r.returncode: print('CONFLICT',h,r.returncode); n['bad']+=1; open(O+'/'+h+'.conflict','wb').write(r.stdout); continue
    if pm(base,kit)!=pm(now,r.stdout): print('PROOF differs',h); open(O+'/'+h+'.proof','wb').write(r.stdout); n['bad']+=1; continue
    open(O+'/'+h,'wb').write(r.stdout); n['moved']+=1; print('LAID',h)
print('LAYHDR',K,n)
