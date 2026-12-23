# addauto.py KDIR ADDR.. : HAND/KIT/A lines of further rows from KDIR/hh v KDIR/no leaf relocations and head_pairs.json (new self from the Leaf line of KDIR/p)
import sys,re,json,subprocess
B='LANEROOT/p9_b7/'; K=sys.argv[1]; src=open(B+'tools/objdiff.py').read().split('(a,ua)')[0]; sv=sys.argv; exec(src); sys.argv=sv
P=json.load(open(B+'ktm/out/_work/head_pairs.json')); P=P.get('pairs',P); SK=('$','__real','??_C','__eh','__except','__CxxFrame','_$')
for a in sys.argv[2:]:
    F,_=rd(K+'/hh/%s.obj'%a); G,_=rd(K+'/no/%s.obj'%a); o=P.get(a+'#self'); t=open(K+'/p/%s.cpp'%a).read(); m=re.search(r'^// *Leaf: *(\S+)',t,re.M); n=m[1] if m and m[1] in G else (o if o in G else None)
    if o not in F or not n: print('SELF?',a,o,o in F,n); continue
    T={s:x for s,x in P.get(a,[])}; R=[]; seen=set()
    if len(F[o][2])!=len(G[n][2]): print('RELOCS',a); continue
    for p,q in zip(F[o][2],G[n][2]):
        if p[1]==q[1] or p[1].startswith(SK) or (p[1],q[1]) in seen: continue
        seen.add((p[1],q[1])); tg=T.get(p[1])
        if not tg: print('NOTARGET',a,p[1][:120],q[1][:120]); continue
        R+=[p[1],q[1],tg]
    r=subprocess.run(['python3',B+'tools2/addrow.py',K,a,'-' if o==n else o,n]+R,capture_output=True,text=True); print(a,'self' if o!=n else 'same',len(R)//3,'pairs',r.stderr[-200:])
