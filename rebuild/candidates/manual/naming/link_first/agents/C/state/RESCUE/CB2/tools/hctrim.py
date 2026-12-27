"""hctrim.py KIT : takes the lines out of HOME_CHANGE.tsv whose home is pick-any at HEAD and in the new object; every other line stays"""
import sys,re,os,shutil
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; K=sys.argv[1]; p=L+'extra/%s/HOME_CHANGE.tsv'%K
D=dict(x.split(' ') for x in [l for l in open(L+'r/%s/selchange.log'%K) if l.startswith('SAME')][0].strip().split(';')[1:])
o=[];g=[]
for l in open(p): (g if D.get(l[:8])=='pick-any' else o).append(l)
shutil.copy(p,L+'tmp/HOME_CHANGE.%s.before'%K); open(p,'w').writelines(o); print(K,'kept',sum(x[:2]=='00' for x in o),'dropped',[x[:8] for x in g],'other lines without a change',[x[:8] for x in o if x[:8] in D])
