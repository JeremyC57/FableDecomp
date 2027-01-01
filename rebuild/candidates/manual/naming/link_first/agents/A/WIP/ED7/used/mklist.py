import sys,re,os; X=sys.argv[1]; K=os.environ['KEEP']; sys.argv=sys.argv[:1]; sys.path.insert(0,K); from lib7 import *
Z={'00c055d0':('same work, other form','sends the same three code words; the code tables are declared only, so the values are read at run time'),'00c057d0':('works on another field','reads and writes strm->data_type (strm+0x2C); Fable.exe uses the byte data_type at s+0x1C, as zlib 1.2.1')}
M={'0040ec50':('other callee','destroys a CWideString (0x0099B510), the home a list<long> base (0x0042AB73); T::VecDel is a made-up name that both rows use'),
'0057de57':('same work, other form','calls the two-part filter where Fable.exe expands it'),'00775c60':('same work, other form','calls the CShopItem constructor where Fable.exe expands it'),
'008a86c0':('cut down','does not search: sets begin and end of the vector to what a declared-only helper returns'),
'00c00e60':('cut down','one match step; compresses nothing and returns nothing'),
'00c1a370':('cut down','skips the last-found node and calls a DeleteNode that has no body anywhere'),
'00cb2f80':('cut down','draws the indicator, the composition string and the candidate list, without the rest of the home (90 of 2,644 bytes)'),
'00cb3420':('cut down','asks GetImeId and calls GetReadingWindowOrientation; reads no string'),
'00cfac40':('same work, other form','calls the CScriptThing constructor where Fable.exe expands it')}
for a in '00d782e0 00e8b750 00ed7640'.split(): M[a]=M['00cfac40']
T2={'00ba9360':('other form, not proven equal','calls helpers of the data bank and of the frame that have no address (PeekGraphicInfoFrame, TouchFrame)'),'00ba9830':('other form, not proven equal','calls PeekGraphic, which has no address')}
T2['00ba95d0']=T2['00ba9360']; T2['00ba9a70']=T2['00ba9830']
xr={}
r=subprocess.run(['python3',K+'/used/xr.py']+sorted({l.split('\t')[1] for l in open(X+'/m1.tsv')}),capture_output=True,text=True).stdout
for l in r.splitlines(): a,n,w=(l.split(' ',2)+[''])[:3]; xr[a]=(n,', '.join(dict.fromkeys(re.findall(r' in (\w{8} \S+|data)',w))))
mp=open(S+'/lanes/LK2/exe_third/build.map',errors='replace').read().split('\n'); loc={}
for l in mp:
    q=l.split()
    if len(q)>3 and ':' in q[0]: loc.setdefault(q[1],set()).add(q[-1][:8])
out=open(K+'/used/C_STRONG_1_LIST.tsv','w'); out.write('\t'.join('row home state size_copy size_home selection_copy selection_home line_row line_home link_of_23_Dec_took what_the_copy_does uses_in_Fable.exe called_from function'.split())+'\n'); n=0
for l in open(X+'/m1.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)<12 or q[7]=='equal' or q[4]!='same': continue
    a,h=q[:2]; s,t=(Z[h] if h in Z else T2[h] if h in T2 else M[a]); n+=1; x=xr.get(h,('0',''))
    out.write('\t'.join((a,h,s,q[5],q[6],q[2],q[3],q[9],q[10],'/'.join(sorted(loc.get(q[11],['name not in that map']))),t,x[0],x[1],q[11]))+'\n')
print(n)
