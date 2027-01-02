"""dtor.py UNIT.. : a group whose destructor has a PDB name but no PDB record of its object and file (an implicit destructor has no line). Main's conditions of 2 January 2027:
(a) every other function of the group from one original object, one file, one class; (b) Fable.exe leads to it: the class's deleting destructor (slot 0 of its table) or another function of the class calls it, or it is that deleting destructor;
(c) it lies between neighbours that the PDB gives to that object and file; (d) the unit's copy is equal with every call target"""
import os,sys,capstone; US=sys.argv[1:]; os.environ['LIB']='1'; sys.argv=['x','w/UN/ctl']; exec(open('w/J/unitgen.py').read()); AL=sorted(a for a in P if LEAF.get(a)); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
NM={}
for l in list(open('w/UN/NAMES_head.tsv',encoding='utf-8'))[1:]: x=l.rstrip('\n').split('\t'); NM[x[0].lower()]=x
def calls(a,n):
    o=int(a,16); d=bytes(rd(o,n)); return {'%08x'%int(i.op_str,16) for i in md.disasm(d,o) if i.mnemonic in('call','jmp') and i.op_str.startswith('0x')}
import bisect
G={}
for l in [l.rstrip('\n').split('\t') for l in open('w/J/DBLGRP.tsv')][1:]: G[l[4]]=l
for u in US:
    g=G[u]; rows=sorted({a for x in g[6].split() for a in ROWS[x]}); O_={a:origin(NM[a][1]) or origin(LEAF[a]) for a in rows}; miss=[a for a in rows if not O_[a]]; oth=[a for a in rows if O_[a]]
    ob_=set.intersection(*[{y[0] for y in O_[a]} for a in oth]) if oth else set(); fi=set.intersection(*[{y[1] for y in O_[a] if y[1]!='-'} or {'*'} for a in oth]) if oth else set(); cl={scope(NM[a][1]) for a in rows}
    print('==',u,rows,'names',[NM[a][1][:60] for a in rows]); print('   (a) object',sorted(ob_),'file',sorted(fi),'classes',cl)
    for a in miss or []:
        by=[x for x in AL if scope(NM[x][1] if x in NM else LEAF[x])==scope(NM[a][1]) and x!=a and abs(int(x,16)-int(a,16))<0x40000]; lead=[x for x in by if a in calls(x,120 if NM[x][1].startswith('??_G') else 400)]
        i=bisect.bisect(AL,a); lo=next(((x,origin(NM[x][1])) for x in reversed(AL[:AL.index(a)]) if x in NM and {y for y in origin(NM[x][1]) if y[1]!='-'}),None); hi=next(((x,origin(NM[x][1])) for x in AL[AL.index(a)+1:] if x in NM and {y for y in origin(NM[x][1]) if y[1]!='-'}),None)
        print('   ',a,NM[a][1][:70],'sets',NM[a][5]); print('      (b) called by',[(x,NM[x][1][:50]) for x in lead][:4]); print('      (c) below',lo and (lo[0],sorted(lo[1])[:3]),'above',hi and (hi[0],sorted(hi[1])[:3]))
        o=ob(u); n=own_(o,a); print('      (d)',compare(o,n,a) if n else 'missing')
