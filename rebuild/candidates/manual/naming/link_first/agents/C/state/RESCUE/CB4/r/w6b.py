"""w6b.py: puts `run r/w6b_KIT.sh` before each open build line of queue.txt; the script waits for r/KIT.6bok, which I write after reading clash.py and the full step 6b of the trial objects"""
import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; T=open(L+'r/queue.txt').read().split('\n'); O=[]
for l in T:
    m=re.match(r'^(?:#STOP6 )?([a-z]+\d*|sh) (C_\w+)$',l)
    if m and m.group(1) not in('pt','test','pre','redo') and not l.startswith('#') :
        k=m.group(2); s=L+f'r/w6b_{k}.sh'; open(s,'w').write(f'until [ -f {L}r/{k}.6bok ]; do sleep 5; done\n')
        if not (O and s in O[-1]): O.append('run '+s)
    O.append(l)
open(L+'r/queue.txt','w').write('\n'.join(O))
