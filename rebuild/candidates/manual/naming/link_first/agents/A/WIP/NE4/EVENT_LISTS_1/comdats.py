"""comdats.py ADDR... : (trial tree root) in the new objects $L/ev/ADDR.n.obj: every function and class table with a home among the kit's rows is compared with retail (bytes, and the address each relocation names); prints one line per object and what differs"""
import os,sys,re,glob,struct
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
M={}
for f in glob.glob('rebuild/src/compiled/00/c[0-3]/*.cpp')+glob.glob('rebuild/src/compiled/00/bf/*.cpp'):
    m=re.search(r'^// Leaf: (\?\S+)',open(f,errors='replace').read(),re.M)
    if m: M.setdefault(m[1],set()).add(int(f[-12:-4],16))
for n,v in {'CMixerConfiguration@LHA@':0x12b2828,'CFlagOverride@':0x12b4630,'CAtmos@LHA@':0x12b463c,'CSoundAtmos@':0x12b46fc,'CChannel@LHA@':0x12b53a0,'CSoundAtmosChannel@':0x12b53b0,'?$PKCTRList@VCSoundAtmos@@@':0x12b2888,'?$PKCTRList@VCSoundAtmosChannel@@@':0x12b2848,'CSoundAtmosChannelList@':0x12b46b8,'?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@':0x12b4670,'?$PKCTRUnkeyedList@VCSoundAtmos@@@':0x12b2920,'CSoundAtmosList@':0x12b29b0,'CSoundAtmosBankChannelList@':0x12b28d8,'?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@':0x12b2968,'?$PKCTRItemAdapter@VCSoundAtmos@@@':0x12b28d0,'?$PKCTRItemAdapter@VCSoundAtmosChannel@@@':0x12b28c8}.items(): M['??_7%s@6B@'%n]={v}
for k,v in {'??_7CTypedListBase@@6B@':0x12b1ab0,'??_GCTypedListBase@@UAEPAXI@Z':0xc09890,'__purecall':0xbfea08,'??3@YAXPAX@Z':0xbfe9bc}.items(): M[k]={v}
for l in open(os.environ['KEEP']+'/EVENT_LISTS_1/leaf.tsv'): a,s=l.split(); M[s]={int(a,16)}
T=0; U=set()
for a in sys.argv[1:]:
    p=os.environ['L']+'/ev/%s.n.obj'%a; D=open(p,'rb').read(); s,y=coff(p); eq=tb=0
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
