# outside_ok.py KITDIR IDENT DEFINE: exit 0 when every differing outside copy of step 6b is an unused one that DIFFCOPY_OK.txt names (owner, 2026-12-23); needs SHIP_UNUSED_OK=1
import os,re,sys
K,i,d=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
try: L=[l for l in open(K+'/logs/OUTSIDE_COPIES.txt') if l.startswith('OUTSIDE')]; T=open(K+'/DIFFCOPY_OK.txt').read()
except OSError: sys.exit(1)
R={l.rstrip('\n') for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'outside_ok_lines.txt')) if l.startswith('OUTSIDE')}  # exact lines main has read
ok=set(re.findall(r'^- home 0x[0-9A-F]{8} \S+: (0x[0-9A-F]{8})',T,re.M)); hit={re.search(r'\bv (0x[0-9A-F]{8})',l)[1] for l in L}
good=os.environ.get('SHIP_UNUSED_OK')=='1' and len(L)==d-i and hit==ok and all("own copy at HEAD: pre-existing" in l or (l.rstrip("\n") in R and l.rstrip().endswith("pre-existing, listed; unreferenced]")) for l in L)
print('outside copies: %d lines, %d rows, listed as allowed %d'%(len(L),len(hit),len(ok))); sys.exit(0 if good else 1)
