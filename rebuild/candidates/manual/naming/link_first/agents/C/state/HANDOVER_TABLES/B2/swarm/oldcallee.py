#!/usr/bin/env python3
"""oldcallee.py LANDEDKIT OBJDIR.. : old names a landed kit retired (HAND.tsv old != new) that trial objects still carry in their symbol tables. Last line OLDCALLEE n."""
import sys,subprocess,glob,os,csv
K=sys.argv[1]; P='rebuild/candidates/manual/naming/link_first/agents/C/kits/%s/logs/HAND.tsv'%K
L=[l.split('\t') for l in subprocess.run(['git','show','HEAD:'+P],capture_output=True).stdout.decode('latin1').split('\n')[1:]]
old={x[1]:(x[2],x[3].strip()) for x in L if len(x)>3 and x[1]!=x[2]}; print('retired names',len(old)); n=0
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import objeq_rename as OQ
for d in sys.argv[2:]:
    F=glob.glob(d+'/*.obj')
    for f in F:
        for s in {y['name'] for y in OQ.coff(f)[1].values()} & set(old): n+=1; print(d.split('/')[-3:],os.path.basename(f),s,'->',*old[s])
    print(d[-60:],len(F),'objects')
print('OLDCALLEE',n)
