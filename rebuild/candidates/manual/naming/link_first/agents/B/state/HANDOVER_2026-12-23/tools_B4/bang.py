"""bang.py KDIR PLAN.. : homes of the kit whose own name or kind changes and for which the plan's kind line shows a differing definer outside the kit"""
import sys,subprocess,re
K=sys.argv[1]; O='LANEROOT/sr/ORIG_OPEN/'
rows=set(open(K+'/rows.txt').read().split()); nm={}
for l in open(K+'/own.tsv'):
    p=l.rstrip('\n').split('\t'); nm[p[0]]=p[1:]
ks=subprocess.run(['python3','tools/kinds.py',K],capture_output=True,text=True).stdout; kc=set()
for l in ks.split('\n'):
    m=re.match(r'(\S+) -> (\S+) \d+ (.*)',l)
    if m and m[1]!=m[2]: kc|=set(m[3].split())
for f in sys.argv[2:]:
    for l in open(O+f+'_lines.tsv'):
        p=l.rstrip('\n').split('\t')
        if len(p)>5 and p[1]=='kind' and p[0] in rows:
            b=[x[:-1] for x in re.findall(r'[0-9a-f]{8}!',l)]; b=[x for x in b if x not in rows]; q=re.findall(r'([0-9a-f]{8})\?',l)
            n=nm.get(p[0],['?','?']); ch=('name ' if n[0]!=n[-1] else '')+('kind' if p[0] in kc else '')
            if b or q: print('CHECK' if ch else 'same ',p[0],ch,'differs:',*b,'notcompared:',*q)
