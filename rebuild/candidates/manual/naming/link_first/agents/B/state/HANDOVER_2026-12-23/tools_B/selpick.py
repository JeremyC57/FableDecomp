#!/usr/bin/env python3
# Use: python3 selpick.py TREE NEWOBJ_DIR HEADOBJ_DIR WORK_DIR   (before a build; same arguments as outdiff.py without HAND.tsv, the same WORK_DIR can be used; needs LT set as for the lane tools)
# Gate step 6b's selection change, before the build. NEWOBJ_DIR and HEADOBJ_DIR hold <addr>.obj of every kit row. Lists every name that a kit row's object defines strongly at HEAD and
# emits as a pick-any copy (or no longer defines) now, ALSO names the kit does not give, and compares the copies of landed objects outside the kit with the kit's copy (or, when the row
# dropped the name, with the object of the row whose self it is). STOP = the copy differs and code of that object refers to it; LOOK = differs, not referred to. Exit 1 on a STOP.
import os,sys,subprocess,re
from concurrent.futures import ThreadPoolExecutor
if len(sys.argv)!=5: sys.exit(__doc__ or 'Use: selpick.py TREE NEWOBJ_DIR HEADOBJ_DIR WORK_DIR')
S='<S>/'; W,NO,HH,OD=[os.path.abspath(x) for x in sys.argv[1:5]]; os.makedirs(OD,exist_ok=True); LT=os.environ.get('LT','tools/decomp_pipeline/linux_lane/lane_tools'); CMP=os.path.join(W,LT,'coordinator/kit/comdat_cmp.py')
PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); FL={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",PS,re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b)); FL[k.get('Address','').lower()]=(k.get('Source',''),[x for x in k.get('CompilerFlags','').split() if x not in ('/O2','/Oy','/W3')])
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def syms(o):
    """external names a section of the object defines -> any / strong"""
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; D={}; secs={}; n=num=None
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): n=l[6:]
        elif l.startswith('Section: '): num=l.split('(')[-1].rstrip(')')
        elif l.startswith('StorageClass: External') and num.isdigit() and int(num)>0: D[n]=num
        elif l.startswith('Selection: '): secs[num]=l
    return {n:('any' if 'Any' in secs.get(s,'') else 'strong') for n,s in D.items()}
def used(o,name):
    """a relocation outside the debug sections refers to the name"""
    t=subprocess.run(['llvm-readobj','--relocations',o],capture_output=True,text=True).stdout; dbg=False
    for l in t.split('\n'):
        if l.strip().startswith('Section ('): dbg='.debug' in l
        elif not dbg and (' '+name+' ') in l+' ': return True
    return False
rows=sorted(f[:-4] for f in os.listdir(NO) if re.fullmatch(r'[0-9a-f]{8}\.obj',f)); selfs={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.split('\t')
    if len(q)>1: selfs.setdefault(NA(q[1].strip()),q[0])
C={}   # name -> [reference object, kit rows, dropped]
newany={}
for a in rows:
    if not os.path.exists(f'{HH}/{a}.obj'): sys.exit('no HEAD object for '+a)
    h=syms(f'{HH}/{a}.obj'); n=syms(f'{NO}/{a}.obj'); newany[a]={s for s,k in n.items() if k=='any'}
    for s,k in h.items():
        if k=='strong' and n.get(s)!='strong': C.setdefault(s,[None,[],[]]); C[s][1 if s in n else 2].append(a)
for s in C:
    r=next((a for a in rows if s in newany[a]),None); C[s][0]=f'{NO}/{r}.obj' if r else None
newest={}
for e in os.scandir(S+'orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in newest or m>newest[a][0]: newest[a]=(m,e.path)
J=[]
for a,(m,p) in newest.items():
    if a in newany: continue
    for l in open(p,encoding='utf-8',errors='replace'):
        kk,_,s=l.rstrip('\n').partition('\t')
        if kk!='U' and s in C: J.append((s,a))
def comp(a):
    o=OD+'/%s.obj'%a
    if not os.path.exists(o) and a in FL: subprocess.run(['flock','<S>/sr/.probe1','nice','-n','19','python3','-I','-B',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+FL[a][0],o]+FL[a][1],cwd=W,env=dict(os.environ,FABLE_ROOT=W),capture_output=True)
for s in C:      # a dropped name without a copy in the kit: compare with its home's own object
    if not C[s][0] and any(j[0]==s for j in J):
        h=selfs.get(NA(s))
        if h: comp(h); C[s][0]=OD+'/%s.obj'%h if os.path.exists(OD+'/%s.obj'%h) else None
A=sorted({a for s,a in J})
with ThreadPoolExecutor(1) as ex: list(ex.map(comp,A))
stop=look=0
for s in sorted(C):
    ref,ch,dr=C[s]; js=[a for t,a in J if t==s]; home=selfs.get(NA(s),'-'); bad=[]
    for a in js:
        o=OD+'/%s.obj'%a
        if not os.path.exists(o): bad.append((a,'no object',True)); continue
        if syms(o).get(s) is None: continue      # stale census entry
        if not ref: bad.append((a,'no reference copy',used(o,s))); continue
        if os.path.abspath(ref)==o: continue
        r=subprocess.run(['python3','-B',CMP,s,ref,o,'--norm-anon'],capture_output=True,text=True).stdout
        L=[l for l in r.split('\n') if 'DIFF' in l and not l.startswith(('selection','DIFFERENT'))]
        if L or not r: bad.append((a,next((re.sub(r'\s+',' ',l)[:26] for l in r.split('\n') if l.startswith('size')),'?'),used(o,s)))
    u=[b for b in bad if b[2]]; stop+=len(u); look+=len(bad)-len(u)
    if js or ch: print('NAME',s[:150],'| pick-any now in',','.join(ch) or '-','| dropped by',','.join(dr) or '-','| home',home,'|',len(js),'outside copies,',len(bad),'differ')
    for a,z,_ in u: print('  STOP',a,z,'differs and is referred to')
    for a,z,f in bad:
        if not f: print('  LOOK',a,z,'differs, nothing refers to it')
print(f'selpick: {len(rows)} rows, {len(C)} names lose a strong definition, {len(A)} outside objects read, {stop} STOP, {look} LOOK')
sys.exit(1 if stop else 0)
