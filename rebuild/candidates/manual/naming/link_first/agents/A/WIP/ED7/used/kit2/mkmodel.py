import os
K=os.environ['L']+'/kit_C_USED_2/'; M={}
def s(rows,t):
    for a in rows.split(): M[a]=t
G="the growth of the vector (%s) is STLport's body from the shared header, equal to its home; no name of the row changes"
s('0065574c 0074d3e0 0076a990 00783f00 00788f17 00788f42 0080e4e0','the copy of a CIntelligentPointer counts the pointer, the destroyed one gives it back (shared engine/CIntelligentPointer.h); no name of the row changes')
s('0051a9d0 0051ab90 0051b420 0051ba50','CRegion copies through its own copy constructor / assignment (0x0051A900, 0x00519B80), so no two regions share a block; no name of the row changes')
s('006ca850 006dccc0 007db2e0 00ad85d0','the copied element gets containers of its own; no name of the row changes')
s('00507650',"new regions go in through vector<CRegion>::_M_fill_insert 0x0051D0A0 as in Fable.exe; the wrong copies of it and of its helpers are gone")
s('007a4210',"the deleter calls ~CLightningBeam 0x007A0770 as Fable.exe does, which kills a living beam; the wrong copy of it is gone")
s('00506d40','the deleter of the region graph releases every connection node that it counts; no name of the row changes')
s('009e2e30','the deleters run the virtual destructor of the font banks and symbol maps; no name of the row changes')
s('0051d630','the destroyed layers free the lines of their blockages, copies through the shared model; flag /Gr; no name of the row changes')
for a,h in dict(l.split() for l in '''0044a3b0 0x00433530
004cd400 0x004CCCE0
005fdad0 0x00412330
00666b50 0x00440990
00743e60 0x00743270
007714b0 0x00440990
0077a350 0x00440990
007b7140 0x007B6EF0
008adf90 0x008AD5F0
008ed3b0 0x00433530
008f4990 0x0066C3F0
008f71a0 0x008F7390
00947110 0x00436AC0
00f37030 0x00440990
00f372b0 0x00440990'''.split('\n')).items(): M[a]=G%h
M['008adf90']=M['008adf90'].replace('; no name','; flag /Gr; no name'); M['00a43ff0']="resize(n, x) 0x00A43F20 and the insertion below it are STLport's bodies from the shared header, equal to their homes; flag /Gr; no name of the row changes"
s('004b2b70 0057e2f1 00606300 00775c60 007cb8b0 008a8f20 00a8b990 00e247f0',"the growth of vector<CCharString> is equal to its home 0x00433530 (it did the same work in another form before); no name of the row changes")
s('004c5890 00802190',"insert_unique with a place to try first is STLport's body from the shared header, equal to its home; no name of the row changes")
s('00545b10 00a85050',"the copying of a list goes node by node before the place, STLport's body equal to its home; no name of the row changes")
s('009b5db0 009b6e00',"the range insertion is STLport's body from the shared header, equal to its home; no name of the row changes")
M["00606300"]="the growth of vector<CCharString> is equal to its home 0x00433530 and that of vector<CWideString> to 0x00412330 (both did the same work before); the element copy of CCharString stands in the row with FABLE_FORCEINLINE, as in 0x0047FE83; no name of the row changes"
R=open(K+'rows').read().split(); assert sorted(R)==sorted(M),set(R)^set(M); open(K+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s\n'%(a,M[a]) for a in R))
