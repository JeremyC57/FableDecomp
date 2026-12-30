"""logs6b.py LOG STRONGDEF WHERE: README paragraph sixb.txt and logs/6b.txt, logs/STRONGDEF.txt from the unchanged step 6b"""
import sys,re
S='SCRATCH/';N=S+'lanes/CB3/nc6/';I=S+'lanes/CB3/in/C_NCURE_6/logs/';lg,sd,wh=sys.argv[1:4]
t=open(lg).read();d=open(sd).read();c=re.search(r'(\d+) clashes, (\d+) HEAD debt',t);o=re.search(r'(\d+) define the self: (\d+) identical pick-any copies, 0 T3 pick-any debt, (\d+) pre-existing outside',t)
assert c[1]=='0' and not re.search(r'^CLASH',d,re.M)
H=[l for l in d.split('\n') if l.startswith('HEAD\t')];O=[l for l in d.split('\n') if l.startswith('OUTSIDE\t')];assert len(H)==int(c[2]) and len(O)==int(o[3])
for a,b in(('005E9760','005E5F30'),('00618BE0','006096E0'),('00627400','00627BE0'),('00627400','00628000'),('006604EB','006C1E70')):assert not re.search(a+'.*'+b,d,re.I),(a,b)
assert all('new self (pickany)' in l and '0x00660DD8' in l and 'unreferenced' in l for l in O)
p=f"""- **Step 6b ({wh}, the gate's own script, unchanged; logs/6b.txt, logs/STRONGDEF.txt):** 0 clashes. {len(H)} pairs of HEAD stay: copies of ordinary functions that a row needs in sight and that stand in it at HEAD already. {o[1]} landed objects outside the kit define a name that is new here: {o[2]} copies are identical to the home, the other {o[3]} are the unused copies of 0x00660DD8 named on top. One early check of this builder's own build line (clash_t.py) lets through only pairs that HEAD has with the same name, home, row and selections (the user's answer of 2026-12-28 for it: "Let old ones through"); the full gate is unchanged and knows no such list."""
open(N+'sixb.txt','w').write(p+'\n');cl=lambda x:re.sub(r'SCRATCH
print(p)
