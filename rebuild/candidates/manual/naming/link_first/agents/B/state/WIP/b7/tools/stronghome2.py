# stronghome2.py OBJDIR HEADOBJDIR ADDR...: every function COMDAT NEW in OBJDIR/<a>.new.obj against OBJDIR/<a>.head.obj whose landed home row (the tracker's
# self_leaf, all landed rows) defines it strongly; homes compiled from the HEAD copy $S/p9_b7/hw into HEADOBJDIR. Prints comdat_cmp of the copy v the home.
import json,os,sys,subprocess
src=open('/opt/fable_lane/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0]; exec(src)
O,HO=sys.argv[1:3]; A=sys.argv[3:]; W=os.environ['W']; base=json.load(open('/opt/fable_lane/p9_b7/k30x/out/_work/base.json'))
H={}
for a,r in base.items():
    if r.get('landed')=='y' and r.get('self_leaf'): H.setdefault(r['self_leaf'],[]).append(a)
N={}
for a in A:
    F,_=rd(O+'/%s.head.obj'%a); G,_=rd(O+'/%s.new.obj'%a)
    for s in G:
        if s not in F and s in H and a not in H[s]: N.setdefault(s,[]).append(a)
print(len(N),'new copies with a landed home')
for s,rs in sorted(N.items()):
    for h in H[s]:
        p=HO+'/%s.obj'%h
        if not os.path.exists(p): subprocess.run(['bash','/opt/fable_lane/p9_b7/k30x/one.sh',h,HO],env=dict(os.environ,HW='/opt/fable_lane/p9_b7/hw'))
        if not os.path.exists(p): print('NOOBJ',h,s[:90]); continue
        X,_=rd(p); x=X.get(s); st='undefined' if not x else 'strong' if x[0] in(0,1) else 'pickany'
        c=subprocess.run(['python3',os.environ['LT']+'/coordinator/kit/comdat_cmp.py',s,O+'/%s.new.obj'%rs[0],p],capture_output=True,text=True,cwd=W).stdout
        d=[l.split('\t')[0] for l in c.splitlines() if l.endswith('DIFF')]
        if st!='pickany' or d: print(st,h,len(rs),rs[:3],'differs in',d or '-',s[:110])
