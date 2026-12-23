"""prove2.py HEADDIR NEWDIR ROW... : a row that stops defining copies, whatever they are (kit 2 on). gone = externals HEAD's object defines and the new one does not. Per row:
 1. decl_check.rest_equal: the rest of the object, own function included, is unchanged
 2. every newly undefined name is the landed name of one row (its home), and every reference the unchanged sections make to it is read in Fable.exe (sections = the own function and copies with a landed row; the same
    offset there) and goes to that home. A name that the own function does not use itself is printed with INDIRECT and the section(s) that use it
 3. every other gone name was named by gone bodies only
Prints a line per row and a detail line per undefined name."""
import sys,os,struct,collections,subprocess,re
W=os.environ['W'];sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'];os.chdir(W)
import decl_check as DC, census_pairs as CP
from objeq_rename import N
E=open(os.environ['FABLE_EXE'],'rb').read();pe=struct.unpack_from('<I',E,60)[0];ns=struct.unpack_from('<H',E,pe+6)[0];op=struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(ns)]
def rd(va,n=4):
    r=va-0x400000
    for vs,rva,rs,ro in SEC:
        if rva<=r<rva+max(vs,rs): return E[ro+r-rva:ro+r-rva+n]
def val(va,t): w=struct.unpack('<i',rd(va))[0]; return (va+4+w)&0xffffffff if t==0x14 else w&0xffffffff
def selfs(rows):
    ENT=CP.catalog(W);P,_=CP.pairs(W,os.environ['CENSUS_CACHE'],ent=ENT); d={k[:-5]:v for k,v in P.items() if k.endswith('#self') and v}
    for a in rows:
        r=CP.pairs_of_text(os.environ['CENSUS_CACHE'],a,subprocess.run(['git','cat-file','--filters','HEAD:rebuild/src/compiled/'+ENT[a]['Source']],capture_output=True).stdout)
        if r: d[a]=r[1]
    for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): d.setdefault(q[0],q[1])
    return d
def check(a,hd,nd,S_,AT):
    h=hd+'/'+a+'.obj';n=nd+'/'+a+'.obj';bad=[];det=[]
    if not(os.path.exists(h) and os.path.exists(n)): return ['no object'],[],0
    hs,hy=DC.read(h);s,ny=DC.read(n)
    D=lambda y:{N(z['name']) for z in y.values() if z['sec']>0 and z['cls']==2};U=lambda y:{N(z['name']) for z in y.values() if z['sec']==0 and z['cls']==2}
    gone=D(hy)-D(ny);und=U(ny)-U(hy);leaf=N(S_.get(a,'?'))
    if leaf not in D(ny): bad.append('own function not in the new object: '+leaf[:80])
    ok,why=DC.rest_equal(h,n,gone)
    if not ok: bad.append(why)
    if not gone: bad.append('nothing is gone')
    if und-gone: bad.append('undefined, not defined before: '+str(sorted(und-gone))[:160])
    use=collections.defaultdict(list)
    for i,sc in enumerate(s):
        if sc['name'].startswith('.debug'): continue
        own=[z for z in ny.values() if z['sec']==i+1 and z['cls']==2 and z['name'][:1]!='.']
        for o,x,t in sc['rel']:
            nm=N(ny[x]['name'])
            if nm in und:
                c=[z for z in own if z['value']<=o]; z=max(c,key=lambda q:q['value']) if c else None
                use[nm].append((N(z['name']) if z else '(%s)'%sc['name'],o-(z['value'] if z else 0),t))
    for k in sorted(und):
        hm=AT.get(k,set())
        if len(hm)!=1: bad.append('no single landed row for %s: %s'%(k[:90],sorted(hm)))
        for who,o,t in use[k]:
            if who==leaf: base=int(a,16);tag='own'
            else: b=AT.get(who,set()); base=int(min(b),16) if len(b)==1 else None; tag='INDIRECT via '+who[:90]
            if base is None: det.append('%s %s+%x: no landed row of the user'%(k[:80],tag,o)); bad.append('unread reference'); continue
            v=val(base+o,t); good={'%08x'%v}==hm; det.append('%s -> %s | %s 0x%08X+%x -> 0x%08X %s'%(k[:100],min(hm) if hm else '?',tag,base,o,v,'OK' if good else 'WRONG'))
            if not good: bad.append('retail goes elsewhere')
    return bad,det,len(gone)
if __name__=='__main__':
    hd,nd=sys.argv[1:3];rows=sys.argv[3:];S_=selfs(rows);AT=collections.defaultdict(set)
    for k,v in S_.items(): AT[N(v)].add(k)
    ok=0
    for a in rows:
        bad,det,g=check(a,hd,nd,S_,AT); ok+=not bad; print(a,'BAD' if bad else 'OK','gone=%d'%g,' ; '.join(dict.fromkeys(bad)),sep='\t')
        for d in dict.fromkeys(det): print('   ',d)
    print(ok,'of',len(rows),'OK')
