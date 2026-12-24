"""oldnames.py CMPDIR ROWFILE : which old callee names of plans C3/C4/C7 (any group) the new objects of the rows still reference or define"""
import sys,os,re,subprocess
PL=os.environ['PL'];D=sys.argv[1];rows=[l[:8].lower() for l in open(sys.argv[2]) if re.match('^[0-9a-f]{8}',l)]
E={}
for p in('C4','C7','C3'):
    for l in open(PL+'/%s/EDITS.tsv'%p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)<6 or not q[3].startswith(('?','_')) : continue
        m=re.search(r'_([0-9a-f]{8})\.cpp',q[2]) or re.search(r'(?:0x)?([0-9a-fA-F]{8})$',q[2])
        if m: E.setdefault(m.group(1).lower(),set()).add((p,q[0],q[3],q[4],q[5]))
for a in rows:
    if a not in E: continue
    o='%s/%s.new.obj'%(D,a)
    if not os.path.exists(o): print(a,'NO OBJECT'); continue
    b=open(o,'rb').read()
    n=int.from_bytes(b[12:16],'little'); s=int.from_bytes(b[8:12],'little'); st=s+18*n; names={}; i=0
    while i<n:
        e=b[s+18*i:s+18*i+18]; nm=e[:8]
        if nm[:4]==b'\0\0\0\0': k=st+int.from_bytes(nm[4:],'little'); nm=b[k:b.index(b'\0',k)]
        names[nm.rstrip(b'\0').decode('latin1')]=int.from_bytes(e[12:14],'little',signed=True); i+=1+e[17]
    for p,g,old,new,h in sorted(E[a]):
        print(a,p,g,'STILL' if old in names else 'ok   ','%s'%('def' if names.get(old,0)>0 else 'use') if old in names else '', old[:95] if old in names else '', '->', new[:90], h, '' if new in names else '[new name absent]')
