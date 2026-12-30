# witonly.py KIT LOG: exit 0 when the pre-check passed, or stopped at the tracker only for rows whose DATUM_WITNESSES.tsv line the full gate renews at step 4w, which the pre-check leaves out
import os,re,sys
K,log=sys.argv[1:3]; t=open(log).read(); f=os.environ['KITS']+'/'+K+'/DATUM_WITNESSES.tsv'
if 'PRECHECK_PASS' in t: sys.exit(0)
w={l.split('\t')[0] for l in open(f).read().splitlines()[1:]} if os.path.exists(f) else set()
u=re.findall(r'^UNEXPECTED (\w+) (.*)$',t,re.M); m=re.search(r'^moves (\d+) expected (\d+)',t,re.M)
ok=w and t.rstrip().endswith('CHAIN_STOP tracker') and u and all(a in w and v=="('agree_std', 'standin')" for a,v in u) and 'MISSING' not in t and re.search(r'outside EXPECTED_MOVES: 0\s',t) and int(m[1])==int(m[2])+len(u)
print('pre-check: tracker stops only for '+' '.join(a for a,_ in u)+', the row(s) of DATUM_WITNESSES.tsv; step 4w (full gate) renews the line' if ok else 'pre-check failed'); sys.exit(0 if ok else 1)
