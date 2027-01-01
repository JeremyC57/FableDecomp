"""mktables.py : extra/*.tsv, MODEL.tsv, C_STRONG_2C.tsv from rows.txt, unwind.txt, HAND.tsv and the tables of the tree"""
import os,re
K=os.environ['L']+'/kit_C_STRONG_2C/'; W=os.environ['W']+'/'; os.makedirs(K+'extra',exist_ok=True)
R=open(K+'rows.txt').read().split(); U=open(K+'unwind.txt').read().split(); H=[l.split('\t') for l in open(K+'HAND.tsv').read().split('\n')[1:] if l]
S={p[0]:(p[1],p[2]) for p in H if p[0]==p[3]}; assert len(S)==13,len(S)
rd=lambda p:[l.split('\t') for l in open(W+p,encoding='utf-8',errors='replace').read().split('\n') if l]
cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read()
def field(a,f): i=cat.index("Address = '%s'"%a); m=re.search(r"%s = '([^']*)'"%f,cat[i:cat.index('}',i)]); return m and m[1]
def put(f,h,L): open(K+'extra/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in L)); print(f,len(L))
NODE='PKCTRRedblackMapNode<unsigned long, SOpenFile *>'; MAP='PKCTRRedblackMap<unsigned long, SOpenFile *>'; BOX='PKCMailbox<SFileRequest>'; QUE='PKCStaticQueue<SFileRequest>'; M='PKCDefaultFileManager'
LAB={}
for a,m in (('00c1ae20','PKCTRRedblackMap'),('00c1ae50','Find'),('00c1b200','RotateLeft'),('00c1b250','RotateRight'),('00c1b470','InsertFixup'),('00c1b560','DeleteFixup'),('00c1b720','Insert'),('00c1b7d0','Remove')): LAB[a]=(MAP,m)
LAB.update({'00c1b1e0':('IMapNodeAllocator<%s>'%NODE,'Release'),'00c1b320':('CMapNodeAllocator<%s>'%NODE,'Free'),'00c1b330':('CMapNodeAllocator<%s>'%NODE,'Allocate'),
 '00c1adb0':(BOX,'~PKCMailbox'),'00c1afb0':(QUE,'GetCount'),'00c1afc0':(QUE,'IsFull'),'00c19f60':('PKCFileManager','~PKCFileManager'),'00c19f70':('PKCFileManager',"`scalar deleting destructor'"),
 '00c1a510':(M,'OpenFile'),'00c1a870':(M,'ReleaseFile'),'00c1a9c0':(M,'AsyncReadThread')})
MOD={**{a:m for a,(m,_) in LAB.items()},'00c1a070':M,'00c1aea0':QUE,'00c1b340':QUE,'00c1afd0':BOX,'00c1b030':BOX,'00c1b130':BOX}
FL='/O2 /Oy /W3 /EHsc /Ob1'; C=[]
for a in R+U: C.append((a,'CompilerFlags',field(a,'CompilerFlags') or '-',FL))
for a,m in sorted(MOD.items()):
    o=field(a,'Module')
    if o!=m: C.append((a,'Module',o,m))
put('CATALOG_EDITS.tsv','address\tfield\told\tnew',C); open(K+'CATALOG_EDITS.tsv','w').write(open(K+'extra/CATALOG_EDITS.tsv').read())
RULE='defined in the class, libpk/PKCDefaultFileManager.h; in Fable.exe it stands behind the ordinary functions of PKCDefaultFileManager.cpp (00c19f90 to 00c1ac40), among the templates of PKCStaticQueue.h and PKCMailbox.h'
put('HOME_CHANGE.tsv','address\tfrom\tto\trule',[('00c1adb0','NODUPLICATES','ANY',"the compiler's own destructor of the class template PKCMailbox, pick-any by itself; the line is for its unwind row 012121e0"),('00c1b2a0','NODUPLICATES','ANY',RULE),('00c1b6d0','NODUPLICATES','ANY',RULE+'; written in place in 00c1ac40 under /Ob1: as an ordinary function it is not, and 00c1ac40 differs')])
open(K+'HOME_CHANGE.tsv','w').write(open(K+'extra/HOME_CHANGE.tsv').read())   # the builder reads it beside the kit's input
man={q[0]:q for q in rd('rebuild/manifest/functions.tsv')}; can={q[0]:q for q in rd('rebuild/oracles/auto-re-candidates.tsv')}; des={q[0]:q for q in rd('rebuild/oracles/descriptive_names.tsv')}
WHY={'00c1ae20':'sets up the sentinel and keeps the allocator; called by the constructor of the manager 0x00C1AC40','00c1ae50':'looks a key up and gives its value back; five calls in PKCDefaultFileManager.cpp','00c1b1e0':'hands the node to slot 0 and clears the pointer; called by Remove 0x00C1B7D0',
'00c1b200':'left rotation of a red-black tree','00c1b250':'right rotation of a red-black tree','00c1b320':'slot 0 of the class table 0x012B30EC: operator delete','00c1b330':'slot 1 of the class table 0x012B30EC: a new node of 24 bytes',
'00c1b470':'repairs the tree after Insert 0x00C1B720','00c1b560':'repairs the tree after Remove 0x00C1B7D0','00c1b720':'puts a key and its value into the tree; called by OpenFile 0x00C1A510','00c1b7d0':'takes a key out of the tree; called by CloseFile 0x00C1A370 and ReleaseFile 0x00C1A870',
'00c1adb0':'semaphore at +0x1C, then lock at +0x00, the members of PKCMailbox.h in reverse order; no caller, 0x00C1B2A0 holds the same work in place','00c1b030':'waits for the semaphore and hands the item back by value, through the hidden pointer; its trace names libpk\\PKCMailbox.h line 63; called by AsyncReadThread 0x00C1A9C0'}
WHY.update({'00c19f60':'stores the class table 0x012B2FB8 and nothing else; the destructor of the manager 0x00C1A230 stores the same table last, as a base class does','00c19f70':'slot 1 of the class table 0x012B2FB8; stores that table, then operator delete when bit 0 is set',
'00c1a510':'writes the trace .\\PKCDefaultFileManager.cpp lines 101 to 132; CreateFileW, a new SOpenFile, Insert 0x00C1B720 into the map; called by Open 0x00C1ABB0','00c1a870':'writes the trace .\\PKCDefaultFileManager.cpp; closes the handle and takes the file out of the map when nobody uses it; called by CDefaultAudioFile::Close 0x00C32FA0',
'00c1a9c0':'the loop of the reading thread: Receive 0x00C1B030, SetFilePointer, ReadFile, callback; called by ThreadProc 0x00C1AC30, which the constructor gives to CreateThread','00c1afb0':'slot 2 of the class table 0x012B2FC8; returns the count at +0x0C','00c1afc0':'slot 3 of the class table 0x012B2FC8; count >= capacity'})
TPL='; a template, because VC7.1 expands InsertFixup and DeleteFixup to the bytes of Fable.exe only then (inline or ordinary functions of the same file differ under /Ob1) and the twelve ordinary functions of the file end before it; the template parameters are not provable from the bytes'
BOXT='; the class is named by its trace, the item type is descriptive'
D=[]
for a,(o,n) in sorted(S.items()):
    D.append(('replace' if a in des else 'add',a,n,'style','libpk, no PDB or RTTI for the class; '+WHY[a]+(BOXT if a in('00c1adb0','00c1b030') else TPL)+'; no PDB / RTTI name found; insufficient naming evidence; was:'+o))
    if a in des: assert des[a][1]==o,(a,des[a][1],o)
for a,n,w in (('012b2fc0','??_7?$IMapNodeAllocator@U?$PKCTRRedblackMapNode@KPAUSOpenFile@@@@@@6B@','class table of the allocator interface of the map: two pure slots, stored once, at 0x00C1AE12'),('012b3084','??_7?$PKCQueue@USFileRequest@@@@6B@','class table of the queue interface of libpk/PKCStaticQueue.h: four pure slots, stored once, at 0x00C1B1D2; the landed object of 0x00C1B340 writes it'),('012b30ec','??_7?$CMapNodeAllocator@U?$PKCTRRedblackMapNode@KPAUSOpenFile@@@@@@6B@','class table of the heap allocator of the map: Free 0x00C1B320, Allocate 0x00C1B330; was:??_7CMapNodeAllocator@@6B@')):
    D.append(('add',a,n,'style','libpk, no PDB or RTTI for the class; '+w)); assert a not in des
put('DESCRIPTIVE.tsv','action\taddress\tsymbol\tbasis\tnote',D)
put('LABELS.tsv','address\tname\tevidence',[(a,m+'::'+f,WHY[a]) for a,(m,f) in sorted(LAB.items())])
put('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',[(a,m,f,man[a][1],man[a][2]) for a,(m,f) in sorted(LAB.items()) if (man[a][2],man[a][1])!=(m,f)])
put('ORACLE_EDITS.tsv','address\tfield\told\tnew',[(a,'name',can[a][1],m+'::'+f) for a,(m,f) in sorted(LAB.items()) if can[a][1]!=m+'::'+f])
def md(a): return 'the unit: the twelve ordinary functions of PKCDefaultFileManager.cpp in the order of Fable.exe; new test' if a=='00c1ac40' else 'becomes a thin row of the unit 0x00C1AC40; new comment head; new test on the unit\'s object'
open(K+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s\n'%(a,md(a)) for a in R)); open(K+'C_STRONG_2C.tsv','w').write(open(os.environ['L']+'/kit_C_STRONG_2A/C_STRONG_2A.tsv').read().split('\n')[0]+'\n')
# class tables without type information: two objections of vtgate2, the same in all 76 objects, because every row compiles the whole unit
def accept(a): return ("??_7?$IMapNodeAllocator@U?$PKCTRRedblackMapNode@KPAUSOpenFile@@@@@@6B@ 0x012B2FC0, 2 slots, both __purecall 0x00BFEA08, stored once in Fable.exe, at 0x00C1AE12 in the constructor 0x00C1AE10; "
 "??_7?$PKCQueue@USFileRequest@@@@6B@ 0x012B3084, 4 slots, all __purecall 0x00BFEA08, stored once, at 0x00C1B1D2 in the constructor 0x00C1B1D0 (the landed object of 0x00C1B340 writes this table at the head already); "
 "0x012B30EC is OK: 0x00C1B320, 0x00C1B330, stored in 0x00C1B310. No landed row binds the two addresses, no type descriptor (libpk has no RTTI); every slot read and equal (logs/vtnortti_%s.txt)"%a)
put('VT_ACCEPT.tsv','address\tverdict',[(a,accept(a)) for a in sorted(R+U)])
mv={'00c1adb0':('standin','agree_descriptive'),'00c1ae20':('agree_unverified','agree_descriptive'),'00c1b030':('agree_unverified','agree_descriptive'),'012121e0':('standin','agree_std'),'01212240':('agree_unverified','agree_std'),'01212248':('agree_unverified','agree_std'),'012b2fc0':('-','agree_descriptive'),'012b3084':('-','agree_descriptive')}
put('EXPECTED_MOVES.tsv','address\tfrom\tto',[(a,)+x for a,x in sorted(mv.items())])
put('MODEL_TESTS.tsv','address\ttest\twhy',[(a,'staged' if a=='012122a4' else 'HEAD',('only the name of the node class changes in the test; ' if a=='012122a4' else '')+"an unwind row: its bytes do not change, its file includes the unit now; the test is a model that does not run the object") for a in sorted(U)])
