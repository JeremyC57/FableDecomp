"""ucline.py KIT : README sentence about used copies counts every compiled row (main, 2026-12-26 07:0x); run xrcopies.sh first"""
import sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; X=S+'codex_review/kits/%s/'%K; p=X+'README.md'; t=open(p).read()
n=len([l for l in open(X+'rows.txt') if l.strip() and l[0]!='#']); o="- No used copy in the kit's objects differs from its home."
print('ucline',K,n,t.count(o))
if t.count(o)==1: open(p,'w').write(t.replace(o,"- No used copy in the objects of the %d compiled rows differs from its home, the landed rows that run with the kit included."%n))
