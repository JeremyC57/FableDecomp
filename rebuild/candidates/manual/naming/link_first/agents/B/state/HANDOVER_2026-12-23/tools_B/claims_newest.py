import re,sys
# newest claim line of each address / header path (docs/COORDINATION.md section 2: the newest line for an item wins)
def newest(path):
    n={}
    for i,l in enumerate(open(path,encoding='utf-8').read().splitlines()):
        c=l.split('\t')
        if len(c)<5: continue
        for k in set(re.findall(r'\b[0-9a-f]{8}\b|rebuild/include/[\w/]+\.h',re.sub(r'0x([0-9A-Fa-f]{8})',lambda m:m[1].lower(),c[2]))):
            n[k]=(i+1,c[1],c[4],c[5] if len(c)>5 else '')
    return n
if __name__=='__main__':
    n=newest(sys.argv[1]); b=[k for k in n if n[k][1]=='B' and n[k][2]=='claimed']
    print(len(n),'items, B holds',len(b),'rows',sum(k[0]!='r' for k in b),'headers',sum(k[0]=='r' for k in b))
    for a in sys.argv[2:]: print(a,n.get(a))
