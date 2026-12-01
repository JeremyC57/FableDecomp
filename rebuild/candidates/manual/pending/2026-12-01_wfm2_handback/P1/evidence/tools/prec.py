#!/usr/bin/env python3
# prec.py : for every pick-any-vs-landed-strong pair (ownerkind.tsv DUPLICATE, mine comdat:Any), find HEAD objects in work/head/wd (other than the owner)
# that define the same symbol pick-any, and say whether that HEAD copy is object-identical to ours (section bytes + reloc symbol list).
import sys, re, subprocess, csv, os, glob, struct
P='/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfm2/P1'
def coff(obj):
    d=open(obj,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; symoff,nsym=struct.unpack_from('<II',d,8); strtab=symoff+18*nsym
    def name(b):
        if b[:4]==b'\0\0\0\0': o=struct.unpack_from('<I',b,4)[0]; e=d.index(b'\0',strtab+o); return d[strtab+o:e].decode('latin1')
        return b.rstrip(b'\0').decode('latin1')
    syms=[]; i=0
    while i<nsym:
        b=d[symoff+18*i:symoff+18*i+18]; nm=name(b[:8]); val,sec,typ,sc,naux=struct.unpack_from('<IhHBB',b,8)
        aux=d[symoff+18*(i+1):symoff+18*(i+1)+18] if naux else b''
        syms.append((i,nm,val,sec,sc,aux)); 
        for k in range(naux): syms.append((i+1+k,None,0,0,0,b''))
        i+=1+naux
    byidx={s[0]:s for s in syms}
    secs=[]
    for k in range(ns):
        o=20+40*k; rs,rp,relp=struct.unpack_from('<III',d,o+16); nrel=struct.unpack_from('<H',d,o+32)[0]; ch=struct.unpack_from('<I',d,o+36)[0]
        secs.append((rs,rp,relp,nrel,ch))
    sel={}
    for s in syms:
        if s[1] is not None and s[4]==3 and s[5] and s[2]==0 and s[3]>0: sel[s[3]]=s[5][14]
    res={}
    for s in syms:
        if s[1] is None or s[4]!=2 or s[3]<=0: continue
        rs,rp,relp,nrel,ch=secs[s[3]-1]
        body=bytearray(d[rp:rp+rs]); rel=[]
        for r in range(nrel):
            va,si,ty=struct.unpack_from('<IIH',d,relp+10*r); rel.append((va,byidx[si][1],ty)); body[va:va+4]=b'\0\0\0\0'
        res[s[1]]=(sel.get(s[3],0) if ch&0x1000 else -1, bytes(body), tuple(rel))
    return res
C={}
def get(o):
    if o not in C: C[o]=coff(o)
    return C[o]
heads={os.path.basename(f)[:8]:f for f in glob.glob(P+'/work/head/wd/*/*/*/????????.obj')}
SEL={2:'Any',1:'NoDuplicates',-1:'non-COMDAT'}
for a in sys.argv[1:]:
    mine=get(f'{P}/work/pay/{a}/wd_st/{a[:2]}/{a[2:4]}/{a}/{a}.obj'); out=[]
    for r in csv.DictReader(open(f'{P}/work/pay/{a}/ownerkind.tsv'),delimiter='\t'):
        if r['verdict']!='DUPLICATE': continue
        sym=r['symbol']; m=mine[sym]; prec=[]
        for h,f in sorted(heads.items()):
            if h==r['owner_row']: continue
            x=get(f).get(sym)
            if x and x[0]==2: prec.append(h+(':identical' if (x[1],x[2])==(m[1],m[2]) else ':differs'))
        ow=get(heads[r['owner_row']]).get(sym)
        oeq='owner_body_identical' if ow and (ow[1],ow[2])==(m[1],m[2]) else ('owner_body_same_bytes_reloc_names_differ' if ow and ow[1]==m[1] else 'owner_body_differs')
        out.append((sym,r['mine'],r['owner_row'],r['owner_selection'],oeq,','.join(prec) or 'none_in_sample'))
    open(f'{P}/work/pay/{a}/precedent.tsv','w').write('symbol\tmine\towner_row\towner_selection\towner_vs_mine\thead_pickany_emitters_in_sample\n'+''.join('\t'.join(x)+'\n' for x in out))
    print('==',a); [print('  ',x[2],x[3],x[4],x[5],x[0][:70]) for x in out]
