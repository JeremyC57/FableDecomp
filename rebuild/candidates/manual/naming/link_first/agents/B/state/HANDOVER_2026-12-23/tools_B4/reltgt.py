"""reltgt.py TREE OBJDIR ADDR.. : every relocation of the row's own function: name in the object, address in retail, and the binding/home of that name in TREE; WRONG when they differ"""
import os,re,sys,struct
R=sys.argv[1]+'/';D=sys.argv[2]+'/'; sys.path.insert(0,R+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
SE=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(ns)]
def rd(va):
    r=va-0x400000
    for vs,v,rs,rp in SE:
        if v<=r<v+rs: return struct.unpack_from('<I',E,rp+r-v)[0]
T={}
for f in('self_symbols.tsv','reloc_bindings.tsv'):
    for l in open(R+'rebuild/oracles/'+f,encoding='utf-8'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: (T.setdefault(q[1],set()).add(q[0]) if f[0]=='s' else T.setdefault(q[0],set()).add(q[1]))
for a in sys.argv[3:]:
    secs,syms=coff(D+a+'.obj'); n=re.search(r'^// Leaf: (\S+)',open('LANEROOT/p9_b4/k10/src/%s.cpp'%a).read(),re.M)[1]; T.setdefault(n,set()).add(a)
for a in sys.argv[3:]:
    secs,syms=coff(D+a+'.obj'); n=re.search(r'^// Leaf: (\S+)',open('LANEROOT/p9_b4/k10/src/%s.cpp'%a).read(),re.M)[1]
    c=[x for x in syms.values() if x['name']==n and x['sec']>0][0]
    for o,i,t in secs[c['sec']-1]['rel']:
        o-=c['value']; v=rd(int(a,16)+o); v=(v+int(a,16)+o+4)&0xffffffff if t==20 else v; m=syms[i]['name']; h=T.get(m,set()); print(a,'+%x'%o,'%08x'%v,m,','.join(sorted(h)) or 'NOBIND','ok' if '%08x'%v in h else 'WRONG')
