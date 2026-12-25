"""own7.py: address of every class table that a row's own function stores: the relocation field of the equal function in Fable.exe"""
import os,re,sys,struct,collections
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
D=os.environ['L']+'/v12/pk/'; E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<8sIIII',E,so+40*i) for i in range(struct.unpack_from('<H',E,pe+6)[0])]
def off(v):
    for n,vs,va,rs,ro in SEC:
        if 0x400000+va<=v<0x400000+va+rs: return v-0x400000-va+ro
ren={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(D+'ren.tsv')}
for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if len(q)>1: ren.setdefault(q[0],q[1])
T=collections.defaultdict(collections.Counter); bad=[]
for a in open(D+'have.lst').read().split():
    s,y=coff(D+'obj/%s.obj'%a); own=[v for v in y.values() if v['name']==ren.get(a) and v['sec']>0]
    if not own: bad.append(a); continue
    x=s[own[0]['sec']] if isinstance(s,dict) else s[own[0]['sec']-1]
    for r in x['rel']:
        o=r[0]; nm=[y[r[1]]['name']]
        if nm and nm[0].startswith('??_7'): 
            f=off(int(a,16)+o); T[nm[0]][ '%08x'%struct.unpack_from('<I',E,f)[0]]+=1
print('no own function',bad,file=sys.stderr)
for n,c in sorted(T.items()):
    if len(c)>1: print('TWO',n,dict(c),file=sys.stderr)
    for v in c: print('%s\t%s'%(n,v))
