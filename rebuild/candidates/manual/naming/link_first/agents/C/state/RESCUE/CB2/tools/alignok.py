#!/usr/bin/env python3
"""alignok.py KIT ALIGNCHK.txt : every row alignchk.py leaves to look at must be named in the kit's align.ok AND stand in rebuild/oracles/size_stretch.tsv at the head (gate step 7d reads that file).
2026-12-27: C_AISTATE_2 built with align.ok naming two of three rows; go.sh only looked whether the file exists."""
import re,subprocess,sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/%s/'%sys.argv[1]
need=[l.split()[1] for l in open(sys.argv[2]) if re.match(r'ALIGN [0-9a-f]{8} ',l) and '(better)' not in l]
ok=open(R+'align.ok').read() if os.path.exists(R+'align.ok') else ''
r=subprocess.run(['git','-C',S+'wt_cb2_g','show','HEAD:rebuild/oracles/size_stretch.tsv'],capture_output=True,text=True); assert r.returncode==0,r.stderr
tab={l.split('\t')[0] for l in r.stdout.splitlines()}
bad=[(a,'not in align.ok' if a not in ok else '','not in size_stretch.tsv at the head' if a not in tab else '') for a in need if a not in ok or a not in tab]
for b in bad: print('ALIGNOK',*b)
print('ALIGNOK %s rows to look at %d, without a line %d'%(sys.argv[1],len(need),len(bad))); sys.exit(1 if bad else 0)
