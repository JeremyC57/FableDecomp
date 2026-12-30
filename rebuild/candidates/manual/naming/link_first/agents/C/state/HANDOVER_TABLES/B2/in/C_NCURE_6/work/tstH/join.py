import re
RE={(q[0],q[1][1:]):q[2] for q in (l.rstrip('\n').split('\t') for l in open('reach.tsv'))}
r=None;J=[]
for l in open('why.out'):
    if l.startswith('====='):r=l.split()[1];continue
    m=re.match(r'  \+(\w+) (.*?)  -> (.*)',l)
    if m:J.append((r,m[1],m[2],m[3].split()[0],m[3],RE.get((r,m[1]+' '+m[2]),'??')))
