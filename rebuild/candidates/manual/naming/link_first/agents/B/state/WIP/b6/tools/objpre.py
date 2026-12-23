"""objpre.py kNN KIT_FOLDER : gate step 7c before the gate: every OWNERS row without a LEAFEQ line, HEAD v new object (builder's, kNN/out/_work/obj) under RENAME.tsv; prints failures, exit 1.
With --fix K: an identity LEAFEQ line is only written by fix.py, never here."""
import sys,os,subprocess,tempfile
k,kit=sys.argv[1:3]; G=sys.argv[3] if len(sys.argv)>3 else None   # a gate folder with own_head / own_new of a stopped run
B='/opt/fable_lane/p9_b6/'; O=B+k+'/out/_work/obj/'; LT=B+'wt2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/'
T=lambda f:[l.split('\t') for l in open(kit+'/'+f).read().split('\n') if l] if os.path.exists(kit+'/'+f) else []
le={q[0] for q in T('LEAFEQ.tsv')}; rn=T('RENAME.tsv'); bad=0; n=0
for q in T('OWNERS.tsv'):
    a=q[0]
    if len(a)!=8 or a in le or a=='address': continue
    h,w=(G+"/own_head/"+a+".obj",G+"/own_new/"+a+".obj") if G else (O+a+".head.obj",O+a+".new.obj")
    if not (os.path.exists(h) and os.path.exists(w)): bad+=1; print(a,'NO OBJECT'); continue
    s=[l for l in T('FILES.tsv') if l[0].endswith('_%s.cpp'%a) and '/src/compiled/' in l[0]]
    if not G and s and '#include "../src/compiled/' in open(kit+'/stage/'+s[0][0],encoding='utf-8',errors='replace').read(): print(a,'INCLUDE ROW without a LEAFEQ line: the builder has no valid HEAD object, compare by hand'); bad+=1
    m=tempfile.mktemp(); open(m,'w').write(''.join('\t'.join(r)+'\n' for i,r in enumerate(rn) if (i==0 or len(r)<3 or r[2] in('',a)) and not r[0].startswith(('$L','$T'))))
    x=subprocess.run(['python3',LT+'kit/lmap.py','--tables',h,w,m],capture_output=True,text=True).stdout
    open(m,'a').write(x); r=subprocess.run(['python3',LT+'objeq_rename.py',h,w,m],capture_output=True,text=True); n+=1
    if r.returncode: bad+=1; print(a,(r.stdout.strip().split('\n') or ['?'])[-1][:160])
print('objpre',n,'compared',bad,'bad'); sys.exit(bad>0)
