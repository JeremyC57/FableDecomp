#!/usr/bin/env python3
"""gdel.py OUT.tsv: every caller row (and landed row) of my entries whose source models a deleting destructor under a stand-in name: its RTTI class,
class table address, landed constructor rows of that class, shared header, how that header declares the destructor, PDB flag."""
import json,re,struct,array,collections,os,sys
W=os.environ['FABLE_ROOT']; os.chdir(os.environ['S']+'/research/C3'); d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]; B=0x400000
secs=[(d[so+40*i:so+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,so+40*i+8) for i in range(n)]
def off(va):
    r=va-B
    for _,vs,rv,rs,po in secs:
        if rv<=r<rv+min(vs,rs): return po+r-rv
def dw(va): o=off(va); return struct.unpack_from('<I',d,o)[0] if o is not None and o+4<=len(d) else None
def cls(col):
    if off(col) is None or dw(col)!=0: return None
    td=dw(col+12); o=off(td) if td else None
    if o is None or d[o+8:o+11]!=b'.?A': return None
    return d[o+8:d.index(b'\0',o+8)].decode('latin1')[3:]
t=next(s for s in secs if s[0]=='.text'); isf=lambda v:B+t[2]<=v<B+t[2]+t[1]
VT=collections.defaultdict(list)   # function -> [(class, table, slot)]
for nm,vs,rv,rs,po in secs:
    if nm not in('.rdata','.data'): continue
    m=min(vs,rs)//4; a=array.array('I'); a.frombytes(d[po:po+m*4]); i=0
    while i<m-1:
        c=cls(a[i]) if a[i]>=B and isf(a[i+1]) else None
        if not c: i+=1; continue
        j=i+1
        while j<m and isf(a[j]): VT[a[j]].append((c,B+rv+4*(i+1),j-i-1)); j+=1
        i=j
if __name__=='__main__':
    selfs={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv')}
    ctors=collections.defaultdict(list)
    for r,s in selfs.items():
        if s.startswith('??0'): ctors[s[3:].split('@@')[0]+'@@'].append(r)
    sys.path.insert(0,'tools'); import locate as Lc
    sys.path.insert(0,W+'/tools/decomp_pipeline'); import naming_status as NS; pdb=NS.pdb_sets(); ent=NS.landed_rows()
    F=json.load(open('tmp/facts2.json')); rows={}
    for e in F:
        for c in e['callers']: rows.setdefault(c['a'],[]).append(e['i'])
        rows.setdefault(e['t'],[]).append(-1)
    out=open(sys.argv[1],'w'); out.write('row\tself\tclass\ttable\tgname\tpdb\tctor_rows\theader\tdtor_in_header\tentries\n'); k=0
    allg=[r for r in ent if VT.get(int(r,16)) and any(x[2]==0 for x in VT[int(r,16)])]
    for r in sorted(rows):
        v=[x for x in VT.get(int(r,16),[]) if x[2]==0]
        if not v or selfs.get(r,'').startswith('??_G'): continue
        cs=sorted({x[0] for x in v})
        for c in cs[:1]:
            nm=c[1:]; g='??_G'+nm+'UAEPAXI@Z'; h=nm.rstrip('@').split('@'); hn='_'.join(reversed(h))
            hp=[p for p in (W+'/rebuild/include/engine/%s.h'%hn,W+'/rebuild/include/engine/%s.h'%h[0]) if os.path.exists(p)]
            dl=''
            if hp:
                f=[x for x in Lc.find(hp[0],'??1'+nm+'UAE@XZ') if x[0].endswith(os.path.basename(hp[0]))]; dl=(str(f[0][1])+': '+f[0][2]) if f else 'none declared'
            out.write('\t'.join([r,selfs.get(r,'') or '-',' '.join(cs),' '.join('%08x'%x[1] for x in v[:3]),g,'+'.join(sorted(pdb.get(g,[]))) or '-',' '.join(ctors.get(nm,[])) or '-',os.path.basename(hp[0]) if hp else '-',dl[:120] or '-',','.join(map(str,sorted(set(rows[r]))))])+'\n'); k+=1
    print(k,'rows; all landed slot-0 rows',len(allg))
