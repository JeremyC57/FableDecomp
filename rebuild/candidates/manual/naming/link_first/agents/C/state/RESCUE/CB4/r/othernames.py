"""othernames.py KIT: lines of KIT.before.txt whose copy calls a name that the kit does not give to that address, and DIFF lines"""
import re,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=sys.argv[1]; n=dict(l.strip().split('=',1) for l in open(L+f'in/{K}/names.txt') if '=' in l); R=set(open(L+f'in/{K}/rows.txt').read().split()); c=0
for l in open(L+K+'.before.txt'):
    if not l.startswith('NEW '): continue
    q=l.split()
    if q[3] in R: continue
    bad=' DIFF ' in l
    for a,h,m in re.findall(r'([0-9a-f]{8}) (\S+) / (\S+?)(?:,|;|$|\s)',l.split('other names')[1] if 'other names' in l else ''):
        if n.get(a,h)!=m: bad=True
    if bad: c+=1; print(l.rstrip()[:400])
print(K,c,'copies outside to look at')
