# strrefs.py <exe> <string>... : VA of each string and every code location holding its address as an imm32, with the catalog/manifest function containing it
import sys,os,struct,bisect,csv
sys.path.insert(0,os.path.dirname(__file__)); import pecut
R='/home/user/FableDecomp'; img=pecut.load(sys.argv[1]); pe,ib,secs=img
starts=[]
for r in csv.DictReader(open(R+'/rebuild/manifest/functions.tsv',encoding='utf-8-sig'),delimiter='\t'):
    try: starts.append((int(r['address'],16),r['module']+'::'+r['name']))
    except: pass
cat={}
for l in open(R+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[int(q[0],16)]=q[1]
starts.sort(); keys=[s[0] for s in starts]
def off2va(o):
    for va,sz,rp,rs in secs:
        if rp<=o<rp+rs: return ib+va+o-rp
tva,tsz,trp,trs=secs[0]
for s in sys.argv[2:]:
    o=-1
    while True:
        o=pe.find(s.encode()+b'\0',o+1)
        if o<0: break
        va=off2va(o); pat=struct.pack('<I',va); p=trp-1; refs=[]
        while True:
            p=pe.find(pat,p+1,trp+trs)
            if p<0: break
            refs.append(ib+tva+p-trp)
        print(f'{s}\t{va:08x}\t{len(refs)} refs')
        for r in refs:
            i=bisect.bisect_right(keys,r)-1; fa,fn=starts[i]
            print(f'    {r:08x}\tin {fa:08x}\t{cat.get(fa,"["+fn+"]")}')
