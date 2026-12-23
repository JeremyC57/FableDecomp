"""kind.py L KDIR: self kind (strong/pick-any) in h and n objects of every row, from HAND.tsv names"""
import sys,subprocess,re
L,K=sys.argv[1:3]
def kind(o,s):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout.split('Symbol {'); sec={}
    for b in t:
        m=re.search(r'Section: (\S+) \((\d+)\)',b); 
        if m and 'Selection:' in b: sec[m[2]]=re.search(r'Selection: (\S+)',b)[1]
    for b in t:
        n=re.search(r'Name: (\S+)',b)
        if n and n[1]==s:
            m=re.search(r'Section: (\S+) \((-?\d+)\)',b); return 'static' if 'Static' in b else sec.get(m[2],'strong') if m else 'undef'
    return '-'
seen=set()
for l in open(K+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<4 or q[0]!=q[3] or q[0] in seen: continue
    seen.add(q[0]); h,n=kind(f'{L}/h/{q[0]}.obj',q[1]),kind(f'{L}/n/{q[0]}.obj',q[2]); print(q[0],h,'->',n,'' if h==n else 'CHANGED','NAME' if q[1]!=q[2] else '')
