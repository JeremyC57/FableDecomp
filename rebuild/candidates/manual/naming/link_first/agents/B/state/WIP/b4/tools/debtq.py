"""debtq.py ADDR.. : NEQ copies of k10/f/<a> that HEAD's object g/<a>_h also has as NEQ: same copy or changed (gate step 5 counts a changed one as gained)"""
import re,subprocess,sys
S='/opt/fable_lane/p9_b4/'; sys.path.insert(0,S+'lh'); from st import defs
full=lambda o,s:[x[0] for x in defs(o) if x[0].startswith(s)][0]; C=S+'w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
def neq(p): return {l.split()[-1] for l in open(p) if re.match(r'\s+NEQ',l)}
for a in sys.argv[1:]:
    h,n=neq(S+'k10/g/%s_h/out'%a),neq(S+'k10/f/%s/out'%a); print(a,'HEAD',len(h),'new',len(n),'gained',sorted(n-h))
    for s in sorted(n&h):
        v=subprocess.run(['python3',C,full(S+'k10/f/%s/%s.obj'%(a,a),s),S+'k10/g/%s_h/%s.obj'%(a,a),S+'k10/f/%s/%s.obj'%(a,a)],capture_output=True,text=True).stdout.strip().split('\n')[-1]
        if v!='IDENTICAL': print('   CHANGED',s[:120])
