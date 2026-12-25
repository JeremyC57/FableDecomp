# at2harm.py: k/C_ATEXIT_2/harm: DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt, control logs, for the two list rows
import os,sys,re,subprocess,glob
L=os.environ['L'];S=os.environ['S'];W=os.environ['W']; sys.path.insert(0,L+'/t')
from lib import *
D=L+'/k/C_ATEXIT_2/harm'; os.makedirs(D+'/logs/control',exist_ok=True); PY=S+'/research/venv/bin/python'; HC=LT+'/coordinator/kit/harmless_copy.py'; EV=W+'/rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py'
lo={l.split()[0]:i+1 for i,l in enumerate(open(W+'/rebuild/oracles/link_order.txt')) if l.strip()}
leaf=lambda h: re.search(r'^// Leaf: *(\S+)',open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%h)[0]).read(),re.M)[1]
U={'0121dfe0':'00682810','01229250':'00682810'}
ref=['home\trow\tsymbol\treason']; ok=[]; log=[]
why={'0047ba00':'the copy (20 bytes) calls _M_find, the home (71 bytes) has the search expanded','00429b02':'other registers; 34 bytes for 32','00429fe3':'compiled for speed: the value address is computed before the test; 28 bytes for 26','0042ab33':'the copy (53 bytes) has _M_create_node expanded, the home (37 bytes) calls it','0042b687':'the copy (45 bytes) has insert expanded, the home (26 bytes) calls it'}
for r,u in U.items():
    o=L+'/v12/at2/%s.obj'%r; x=cc(src(r),o,flags(r)); assert os.path.exists(o),x
    if u=='00682810': out=subprocess.run([PY,L+'/t/listemu.py',o],capture_output=True,text=True).stdout
    else: out=subprocess.run([PY,EV,'--exe',os.environ['FABLE_EXE'],'--repo',W,o,'0047ba00','--name',leaf('0047ba00'),'--mem','tree:8/1:ret,key','--mut'],capture_output=True,text=True).stdout
    log.append('## object of 0x%s (unit 0x%s)\n%s'%(r.upper(),u.upper(),out))
    for m in re.finditer(r'(\w{8})  (\d+)/(\d+)  (\w+)  (\d+) runs  blocks home (\S+) copy (\S+)(.*)\n   mistakes found (\d+) of (\d+)',out):
        h,c,n,v,k,bh,bc,_,f,t=m.groups(); s=leaf(h); assert v=='same' and f==t and eval(bh)==1==eval(bc),m[0]
        hs=subprocess.run(['python3',HC,'hash',s,o],capture_output=True,text=True).stdout.strip().split()[-1]; assert re.fullmatch('[0-9a-f]{40}',hs)
        ref.append('\t'.join((h,r,s,why[h]+'. The unit 0x%s has the same copy at HEAD. Cures tried: README'%u.upper())))
        ok.append('- home 0x%s %s (%s bytes, link_order.txt line %d); copy in 0x%s (%s bytes; unit 0x%s, line %d). Same behaviour: %s runs, blocks run in home and copy %s %s, mistakes found %s / %s. Copy sha1 %s.'%(h.upper(),s,n,lo[h],r.upper(),c,u.upper(),lo[u],k,bh,bc,f,t,hs))
open(D+'/DIFFCOPY_REF.tsv','w').write('\n'.join(ref)+'\n'); open(D+'/DIFFCOPY_OK.txt','w').write('Copies of standard library functions that the two thin rows of UNKNOWN_THREAT_OPINION_SOURCE get from their units (owner\'s decision of 2026-12-23), one line per row and function. The list functions ran in logs/control/listemu.py on valid lists. Output: logs/control/emu.txt.\n'+'\n'.join(ok)+'\n')
open(D+'/logs/control/emu.txt','w').write('\n'.join(log)); print(len(ref)-1,len(ok)); print(ok[0]); print(ok[-1])
