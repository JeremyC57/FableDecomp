import subprocess,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; I=L+'in/C_FOREACH_1/'
rows=open(I+'rows.txt').read().split()
o=subprocess.run(['bash',L+'tools/q.sh','C_FOREACH_1']+rows,capture_output=True,text=True).stdout
n={}
for l in o.split('\n'):
    m=re.match(r"([0-9a-f]{8}) SAME \['(.*?)'",l)
    if m: n[m[1]]=m[2]
assert len(n)==12,n.keys()
homes='0065f5d2 007100a0 0071b590 0071b690 0071b700 0085a9c0 0065f056'.split()
open(I+'names.txt','w').write(''.join(f'{r}={n[r]}\n' for r in homes))
