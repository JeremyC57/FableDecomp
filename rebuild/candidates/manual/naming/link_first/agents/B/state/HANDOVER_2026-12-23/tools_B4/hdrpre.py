"""hdrpre.py KDIR : (run in w2 or any clone at HEAD) the header policy of the builder and of the gate before a build: HEAD text against k10/src for each row of KDIR/rows.txt.
STOP = the new text gains a SHARED_HEADER_AVAILABLE / GENERIC_STRUCT warning; HAH = keeps one (line for HDR_AS_HEAD.txt)"""
import sys,os,re,subprocess
B='LANEROOT/p9_b4/'; W=B+'w2'; os.chdir(W); os.environ['FABLE_ROOT']=W; sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); K=B+sys.argv[1]
import hdr_gate as H
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); C={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b)); C[kv.get('Address','').lower()]=kv
n=0; hah=[]
for a in open(K+'/rows.txt').read().split():
    p='rebuild/src/compiled/'+C[a]['Source'].replace('\\','/'); h=open(p,encoding='utf-8',errors='replace').read(); t=open(B+'k10/src/%s.cpp'%a).read(); l,g=H.as_head(h,t,p,C[a].get('Module',''))
    if g: n+=1; print('STOP',a,g)
    elif l: hah.append(a)
print('header policy: %d STOP; HDR_AS_HEAD %d: %s'%(n,len(hah),' '.join(hah)))
