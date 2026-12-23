# allcopies.py OBJDIR HEADOBJDIR WORK ADDR... : every function COMDAT that OBJDIR/<a>.obj defines and HEAD's object of the row lacks (or has with other bytes), against EVERY landed
# row whose self is that symbol (all homes of a multi-home spelling). Homes are compiled from $W (p9_b7/wt2; give a NEW WORK folder per run); a home that is a row of the kit takes its OBJDIR object. Prints DIFFERENT / strong homes and a summary.
import json,os,sys,re,subprocess
S='/opt/fable_lane/'; src=open(S+'p9_b7/tools/objdiff.py').read().split('(a,ua)')[0]; exec(src)
OD,HD,WK=sys.argv[1:4]; A=sys.argv[4:]; os.makedirs(WK,exist_ok=True); W=S+'p9_b7/wt2/'; CMP=W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
P=json.load(open(os.environ.get('PAIRS',S+'p9_b7/k30x/out/_work/head_pairs.json'))); P=P.get('pairs',P); NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); H={}
for k,v in P.items():
    if k.endswith('#self') and v: H.setdefault(NA(v),set()).add(k[:-5])
n=0; same=0; bad=[]; nohome=0
for a in A:
    F,_=rd('%s/%s.obj'%(OD,a)); G,_=rd('%s/%s.obj'%(HD,a)) if os.path.exists('%s/%s.obj'%(HD,a)) else ({},0)
    for s,d in F.items():
        if s in G and G[s]==d: continue
        hs=H.get(NA(s),set())-{a}
        if not hs: nohome+=1; continue
        for h in sorted(hs):
            o='%s/%s.obj'%(WK,h)
            if h in A: o='%s/%s.obj'%(OD,h)
            if not os.path.exists(o): subprocess.run(['bash',S+'p9_b7/k30x/one.sh',h,WK],env=dict(os.environ,HW=W),capture_output=True)
            r=subprocess.run(['python3',CMP,s,o,'%s/%s.obj'%(OD,a),'--norm-anon'],capture_output=True,text=True); t=(r.stdout+r.stderr).strip().splitlines(); n+=1
            if t and t[-1]=='IDENTICAL': same+=1
            else: bad.append((s,h,a,'; '.join(x.replace('\t',' ')[:60] for x in t if 'DIFF' in x or 'rror' in x)))
print('compared',n,'IDENTICAL',same,'other',len(bad),'(defined functions without a landed home:',nohome,')')
for b in sorted(bad): print('  ',*b)
