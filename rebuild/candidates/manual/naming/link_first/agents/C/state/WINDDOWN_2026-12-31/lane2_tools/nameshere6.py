"""nameshere6.py KIT OUT : r/KIT/NAMES_HERE.want (row TAB name with ?A0x* in place of the number TAB address; only lines main has approved) -> the number read from the new object of the row, then
swarm/tool/nameshere.py proves the line and writes research/rd_KIT/names_here.tsv. A name that is not exactly once in the object, or a refusal of nameshere.py, is exit 1. (main, 2026-12-30)"""
import sys,re,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; K,O=sys.argv[1:3]; out=[]
for l in open(S+'lanes/CB2/r/%s/NAMES_HERE.want'%K):
    if not l.strip() or l[0]=='#': continue
    r,n,a=l.rstrip('\n').split('\t'); t=subprocess.run(['objdump','-t','%s/lv/%s/%s/%s/%s.obj'%(O,r[:2],r[2:4],r,r)],capture_output=True,text=True,check=True).stdout
    m=set(re.findall('(?m) ('+re.escape(n).replace(re.escape('?A0x*'),r'\?A0x[0-9a-f]{8}')+')$',t))
    if len(m)!=1: sys.exit('NAMES_HERE STOP %s: %d names like %s'%(r,len(m),n))
    out.append(m.pop()+'\t'+a); print('NAMES_HERE',r,out[-1])
f=O+'/names_here.in'; open(f,'w').write('\n'.join(out)+'\n'); sys.exit(subprocess.run([sys.executable,S+'swarm/tool/nameshere.py',K,f]).returncode)
