import re,sys
old={}
for l in open('../../in/C_NCURE_6/logs/tests_unnoticed.tsv'):
    q=l.rstrip('\n').split('\t');old[q[0],q[1]+' '+q[2]]=q[3:]
for l in open('ctl.log'):
    m=re.match(r'(\w{8}) .*not noticed: (\[.*)',l)
    if 'ERROR' in l:print(l[:200])
    for p in eval(m[2]) if m else ():
        o=old.get((m[1],p))
        if not o or 'not covered' in o[1] or 'no case' in o[1]:print(m[1],p,'|',o and o[0][:60])
