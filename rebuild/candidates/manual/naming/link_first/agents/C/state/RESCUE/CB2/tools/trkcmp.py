"""trkcmp.py BASE.json AFTER.json EXPECTED_MOVES.tsv : only the comparison of step 8 (text of the gate's land_check.sh) on tracker records that a build has written; reads, changes nothing"""
import sys,subprocess
K='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'
t=open(K+'/land_check.sh').read(); i=t.index("python3 - $L/base.json $L/after.json"); s=t.index("\n",i)+1; e=t.index("\nPY\n",s)
r=subprocess.run(['python3','-']+sys.argv[1:],input=t[s:e],capture_output=True,text=True)
print('\n'.join(l for l in r.stdout.split('\n') if not l.startswith('MOVE')),r.stderr[-300:],'exit',r.returncode)
