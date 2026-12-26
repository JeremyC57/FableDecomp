"""hcshow.py KIT : the lines of HOME_CHANGE.tsv without a measured change, from r/KIT/selchange.log"""
import sys,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; K=sys.argv[1]
l=[x for x in open(L+'r/%s/selchange.log'%K) if x.startswith('HOMECHANGE')][0]
X=re.findall(r"'(\w{8})'",l.split('line without a change')[1].split('line of a row')[0])
for x in open(L+'extra/%s/HOME_CHANGE.tsv'%K):
    if x[:8] in X: print('   ',x.rstrip()[:170])
