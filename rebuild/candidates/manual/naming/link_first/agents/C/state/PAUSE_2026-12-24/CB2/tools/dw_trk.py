"""dw_trk.py only|run KITDIR OUT : see pre6.sh. only: exit 0 when every line the tracker stops for is a row of DATUM_WITNESSES.tsv. run: the gate's step 4w
(datum_witness.py) and its step 8 comparison (text of land_check.sh) on the tree with the kit applied."""
import sys,os,re,subprocess
m,D,O=sys.argv[1:]; rows={l.split('\t')[0].strip().lower() for l in open(D+'/DATUM_WITNESSES.tsv').read().splitlines()[1:] if l.strip()}
if m=='only':
    b=[l.split() for l in open(O+'/tracker.txt') if re.match('UNEXPECTED|MISSING',l)]; sys.exit(0 if b and all(x[0]=='UNEXPECTED' and x[1] in rows for x in b) else 1)
K=os.environ['LT']+'/coordinator/kit'
r=subprocess.run(['python3',K+'/datum_witness.py',D,O],capture_output=True,text=True); print('4w:',(r.stdout+r.stderr).strip()[-300:]); 
if r.returncode: sys.exit(1)
subprocess.run(['python3','tools/decomp_pipeline/naming_status.py','--out',O+'/trk2','--dump-rec',O+'/after.json'],capture_output=True,timeout=1800)
t=open(K+'/land_check.sh').read(); i=t.index("python3 - $L/base.json $L/after.json"); s=t.index("\n",i)+1; e=t.index("\nPY\n",s)
r=subprocess.run(['python3','-',O+'/base.json',O+'/after.json',D+'/EXPECTED_MOVES.tsv'],input=t[s:e],capture_output=True,text=True)
open(O+'/tracker.txt','w').write(r.stdout); print('8 (after 4w):',r.stdout.split('\n')[0],'|',r.stdout.strip().split('\n')[-1],'| exit',r.returncode,r.stderr[-200:]); sys.exit(r.returncode)
