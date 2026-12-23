import os,struct
K=os.environ['KEEP']; X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]; n=struct.unpack_from('<H',X,pe+6)[0]
S=[struct.unpack_from('<IIII',X,so+40*i+8) for i in range(n)]
def dw(va):
    r=va-0x400000; vs,v,rs,rp=next(s for s in S if s[1]<=r<s[1]+max(s[0],s[2])); return struct.unpack_from('<I',X,rp+r-v)[0]
WW=dw(0x0126d95c); o='symbol\tshape\tsource\tnote\n'
for c,a,t,h in (('CTCCreatureNavigation','006CC170',0x125ec24,0x6cd7f0),('CTCHeroCentreDoorMarker','0077F570',0x126b044,0x77fed0),('CTCMultiArrow','007CC7D0',0x126ed7c,0x7cc990),('CTCWaterWader','007B5B40',0x0126d95c,WW)):
    assert dw(t)==h,(c,hex(dw(t))); o+='??_G%s@@UAEPAXI@Z\taddr:%08x\tE3_CTCTAB_1\tslot 0 of the class table 0x%08X that 0x%s stores (read in Fable.exe; reached by the leaf through the ??_E alias); gate step 5 grades the copy at 0x%08X\n'%(c,h,t,a,h)
open(K+'/E3_CTCTAB_1/NOHOME_BOOK.tsv','w').write(o); print(o)
p=K+'/fintab.sh'; t=open(p).read()
if 'NOHOME_BOOK' not in t:
    t=t.replace('mkdir -p $K/logs\n','mkdir -p $K/logs; for f in NOHOME_BOOK.tsv VT_ACCEPT.tsv README.md DIFFCOPY_OK.txt; do [ -f $KEEP/$k/$f ] && cp $KEEP/$k/$f $K/; done\n',1); open(p+'.n','w').write(t); os.replace(p+'.n',p)
