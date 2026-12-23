"""comdats.py ADDR... : (trial tree root) in the new objects $L/fa/ADDR.n.obj: every function and class table with a home among the kit's rows is compared with retail (bytes, and the address each relocation names); prints one line per object and what differs"""
import os,sys,re,glob,struct
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
M={}
for f in glob.glob('rebuild/src/compiled/00/c[01]/*.cpp')+glob.glob('rebuild/src/compiled/00/bf/*.cpp'):
    m=re.search(r'^// Leaf: (\?\S+)',open(f,errors='replace').read(),re.M)
    if m: M.setdefault(m[1],set()).add(int(f[-12:-4],16))
H='?$PKCTRKeyedList@UCItem@@K$1??_9@$B3AE@@6B@'; K='?$PKCTRKeyedList@UCItem@@K$1??_9@$BA@AE@@6B@'
for k,v in {'??_7'+H:0x12b1d98,'??_7'+K:0x12b1d50,'??_7?$PKCTRList@UCItem@@@@6B@':0x12b1bc0,'??_7CItemList@@6B@':0x12b1b78,'??_7CItemKeyList@@6B@':0x12b1c40,'??_7CTypedListBase@@6B@':0x12b1ab0,'??_GCTypedListBase@@UAEPAXI@Z':0xc09890,'__purecall':0xbfea08,'??3@YAXPAX@Z':0xbfe9bc,
 '??_7CItemVisitor@@6B@':0x12b260c,'??_7CCollectFreeMatchesA@@6B@':0x12b2614,'??_7CCollectFreeMatchesB@@6B@':0x12b261c,'??_7CCollectAllItems@@6B@':0x12b2624,'??_7CValidateKeyedItems@@6B@':0x12b262c,'??_7CValidateHashedItems@@6B@':0x12b2634}.items(): M[k]={v}
T=0; U=set()
for a in sys.argv[1:]:
    p=os.environ['L']+'/fa/%s.n.obj'%a; D=open(p,'rb').read(); s,y=coff(p); eq=tb=0
    for x in y.values():
        if x['sec']<=0 or x['name'] not in M or len(M[x['name']])>1: continue
        h=min(M[x['name']]); k=x['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16); b=D[pr:pr+sz]; r=rd(h,len(b)); sk={q for ra,i,t in s[k]['rel'] for q in range(ra,ra+4)}; bad=[q for q in range(len(b)) if q not in sk and b[q]!=r[q]]
        for ra,i,t in s[k]['rel']:
            nm=y[i]['name'].replace('??_E','??_G',1); v=(struct.unpack('<I',r[ra:ra+4])[0]+(h+ra+4 if t==20 else 0))&0xffffffff
            if nm in M and v not in M[nm]: bad.append((hex(ra),nm,hex(v)))
            elif nm not in M and x['name'].startswith('??_7'): U.add((nm,hex(v)))
        eq+=not bad; tb+=x['name'].startswith('??_7') and not bad
        if bad: print('DIFFERS',a,x['name'],'%08x'%h,bad[:3])
    print(a,'%d copies equal, %d of them class tables'%(eq,tb))
print('table entries without a home in M:',sorted(U))
