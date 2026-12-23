"""prove.py HEADDIR NEWDIR LIST [ONLYFILE] : EXTRA_RULES R4b, per row. LIST = lists.py output (row ... home=.. function). For each row, gone = its functions.
 1. in HEAD's object every reference of the row's own function to a gone name is read in Fable.exe: it must go to the home's address (direct call, jump or stored address)
 2. + 3. decl_check.rest_equal: the new object is HEAD's object minus the gone definitions (and pick-any helpers only they used)
 4. newly undefined names = the gone names exactly; each has a landed row that defines it
Prints one line per row; last line the counts."""
import sys,os,re,struct,collections
W=os.environ['W'];sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'];os.chdir(W)
import decl_check as DC
from objeq_rename import N
E=open(os.environ['FABLE_EXE'],'rb').read();pe=struct.unpack_from('<I',E,60)[0];ns=struct.unpack_from('<H',E,pe+6)[0];op=struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(ns)]
def rd(va,n=4):
    r=va-0x400000
    for vs,rva,rs,ro in SEC:
        if rva<=r<rva+max(vs,rs): return E[ro+r-rva:ro+r-rva+n]
import census_pairs as CP   # the landed name of every row: the shared census (read only)
import subprocess
ENT=CP.catalog(W); P_,_m=CP.pairs(W,os.environ['CENSUS_CACHE'],ent=ENT)
for a_ in _m:   # an edited row: HEAD's text
    if a_ in open(sys.argv[3]).read():
        r_=CP.pairs_of_text(os.environ['CENSUS_CACHE'],a_,subprocess.run(['git','cat-file','--filters','HEAD:rebuild/src/compiled/'+ENT[a_]['Source']],capture_output=True).stdout)
        if r_: P_[a_+'#self']=r_[1]
self_={k[:-5]:v for k,v in P_.items() if k.endswith('#self') and isinstance(v,str)}
hd,nd,lst=sys.argv[1:4]; only=set(open(sys.argv[4]).read().split()) if len(sys.argv)>4 else None
full={}   # lists.py cuts names at 110 characters
for l in open(os.environ['S']+'/research/RS4/EDITS.tsv'):
    q=l.split('\t'); m=re.search(r'(\?\S+)',q[3]) if len(q)>3 else None
    if m: full.setdefault((q[2][-12:-4],m[1][:110]),m[1])
R=collections.OrderedDict()
for l in open(lst):
    q=l.rstrip('\n').split('\t')
    if only is None or q[0] in only: R.setdefault(q[0],{})[full[(q[0],q[8])]]=re.search(r'home=(\w+)',q[5])[1]
ok=0
for a,g in R.items():
    h=hd+'/'+a+'.obj'; n=nd+'/'+a+'.obj'; bad=[]; info=[]
    if not (os.path.exists(h) and os.path.exists(n)): print(a,'NO OBJECT'); continue
    good,why=DC.rest_equal(h,n,set(g))
    if not good: bad.append(why)
    hs,hy=DC.read(h); s,ny=DC.read(n); leaf=N(self_.get(a,'?none')); G={N(k) for k in g}
    cand=[y for y in hy.values() if N(y['name'])==leaf and y['sec']>0]
    if not cand: bad.append('own function not found under '+leaf[:60])
    else:
        y=cand[0]; seen=collections.Counter()
        for o,x,t in hs[y['sec']-1]['rel']:
            for k,hm in g.items():
                if N(hy[x]['name'])==N(k):
                    va=int(a,16)+o-y['value']; w=struct.unpack('<i',rd(va))[0]; tgt=(va+4+w)&0xffffffff if t==0x14 else w&0xffffffff
                    seen[k]+=1
                    if tgt!=int(hm,16): bad.append('retail goes to %08x, not %s, for %s'%(tgt,hm,k[:60]))
        for k in g:
            info.append('%s refs=%d head=%s'%(g[k],seen[k],DC.strength(h,k)))
            if not seen[k]: bad.append('no reference from the own function to '+k[:70])
    U=lambda sy:{N(z['name']) for z in sy.values() if z['sec']==0 and z['cls']==2}
    D=lambda sy:{N(z['name']) for z in sy.values() if z['sec']>0 and z['cls']==2}
    d=U(ny)-U(hy)
    if d!=G: bad.append('newly undefined differs: '+str(sorted(d^G))[:200])
    for k,hm in g.items():
        if N(self_.get(hm,''))!=N(k): bad.append('home %s is landed as %s'%(hm,self_.get(hm,'-')[:80]))
    ok+=not bad; print(a,'OK' if not bad else 'BAD',' | '.join(info),'also gone: '+str(len(D(hy)-D(ny)-G)),' ; '.join(bad),sep='\t')
print(ok,'of',len(R),'OK')
