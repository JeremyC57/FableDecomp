"""report.py TABLES.tsv: one line per row (OK and how, or the first reason) and per table; needs out/try.tsv"""
import os,sys,pickle,collections
S=os.environ['S']; R=S+'/research/RS2/work/'; T={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/out/try.tsv')}
def pk(d,a):
    p=R+f'{d}/{a}.pkl'; return pickle.load(open(p,'rb')) if os.path.exists(p) else None
res={}; TR=pickle.load(open(R+'truth.pkl','rb')); PV=collections.defaultdict(set); NEED=collections.defaultdict(set)
for x in TR.values():
    for a,l,p_,s in x['slots']:
        if p_: PV[a].add(p_.replace('??_E','??_G')); PV[a,'was']={l}
import re
def names(a,s):
    """BAD slots of vtgate2 whose function is right and only the landed name of its row is not the PDB's: those rows are renamed in the kit"""
    left=[]; got=[]
    for m in re.finditer(r'(\d+) BAD ([0-9a-f]{8}) (\S+) (want|NOTE)([^|]*)',s):
        k,ad,o=m[1],m[2],m[3].replace('??_E','??_G')
        if m[4]=='want' and o in PV.get(ad,()): got.append((ad,o))
        else: left.append(m[0].strip()[:170])
    return got,left
HS={f[:8] for f in os.listdir(S+'/handsrc')} if os.path.isdir(S+'/handsrc') else set(); import glob
HN={a:(re.findall(r'^// Leaf:\s*(\S+)',open(S+f'/handsrc/{a}.cpp').read(),re.M) or [''])[0].replace('??_E','??_G') for a in HS}
def row(a):
    if a in res: return res[a]
    y,v,z=pk('fix3',a),pk('fix4',a),pk('fix2',a); how='hand' if a in HS else 'header' if y and y['ok'] else 'thin' if v else 'own class' if z and z['ok'] else None
    if pk('fix5',a) and a not in HS: how=pk('fix5',a)['how']
    if not how: r=('NO',(z or {}).get('why','not tried'))
    else:
        c=T.get(a)
        if not c: r=('NO','not checked')
        else:
            bad=[] if c[1] in('SAME','NAMES') else ['own function '+c[1]+' '+c[2][:120]]
            g=[]
            if c[2]!='GATE2 OK':
                g,left=names(a,c[5] if len(c)>5 else '')
                if left or not g: bad.append('table: '+(' | '.join(left) or (c[5] if len(c)>5 else c[2]))[:220])
                g=[(ad,o) for ad,o in g if HN.get(ad)!=o]                    # renamed in this run
                for ad,o in g: NEED[ad,o].add(a)
            if c[3]: bad.append('new copy that differs: '+c[3][:160])
            r=('NO','; '.join(bad)) if bad else ('OK',how+(' (names of callees change)' if c[1]=='NAMES' else '')+(' (with the PDB name of '+' '.join(sorted({x for x,_ in g}))+')' if g else ''))
        if how=='own class': r=(r[0],r[1]+' | header: '+((y or {}).get('why') or '')[:140])
    res[a]=r; return r
tb=collections.Counter(); C=collections.Counter(); H=collections.Counter()
for l in open(sys.argv[1]):
    c=l.rstrip('\n').split('\t'); q=[row(a) for a in c[3].split(',')]; ok=all(x[0]=='OK' for x in q); rn=ok and any('(with the PDB name' in x[1] for x in q); hd=ok and all(not x[1].startswith('own') for x in q); tb[('right after a rename' if rn else 'right')+(', header or thin row' if hd else ', a row keeps its own class') if ok else 'open']+=1
    print('TABLE',c[0],c[1],'OK' if ok else 'OPEN')
for a in sorted(res): print(a,*res[a]); C[('OPEN' if res[a][0]=='NO' else 'right after a rename' if '(with the PDB name' in res[a][1] else 'right')]+=1; H[res[a][1].split(' ')[0] if res[a][0]=='OK' else 'open']+=1
print('TABLES',dict(tb)); print('ROWS',dict(C),dict(H))

import struct
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; SE=[struct.unpack_from('<8s4I',d,o+40*i) for i in range(n)]
W=collections.defaultdict(lambda:[0,0]); want={int(a,16) for a,_ in NEED}
for nm,vs,va,rs,rp in SE:
    b=d[rp:rp+rs]
    if nm.startswith(b'.text'):
        for m in re.finditer(rb'[\xe8\xe9]',b):
            i=m.start()
            if i+5<=len(b):
                x=(va+0x400000+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff
                if x in want: W[x][0]+=1
    else:
        for i in range(0,len(b)-3,4):
            x=struct.unpack_from('<I',b,i)[0]
            if x in want: W[x][1]+=1
PN=pickle.load(open(R+'pdbvt.pkl','rb'))[1]
f=open(S+'/out/RENAMES.tsv','w'); f.write('home\told_name\tpdb_name\tpdb_sets\tcalls_in_exe\ttable_slots_in_exe\trows_of_this_run\n')
for (ad,o),v in sorted(NEED.items(),key=lambda z:-len(z[1])):
    st='+'.join(k for k in PN if o in PN[k] or o.replace('??_G','??_E') in PN[k]); w=W[int(ad,16)]
    l='\t'.join([ad,' '.join(x or '-' for x in PV.get((ad,'was'),{'-'})),o,st,str(w[0]),str(w[1]),','.join(sorted(v))]); f.write(l+'\n'); print('RENAME',l[:260])
