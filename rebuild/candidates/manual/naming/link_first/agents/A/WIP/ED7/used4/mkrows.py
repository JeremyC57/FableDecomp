"""mkrows.py : the texts of the nine changed rows, of 0x00676BE0 and 0x00676AD0, and the header, into st/. The texts of 0x00452045, 0x0040FEF0 and 0x00450BA0 are written by hand"""
import os,re,sys,glob; sys.path.insert(0,os.environ['L']+'/kit_USED4'); sys.argv=['x','x','x']; import tr
W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_USED_4/st/'
def put(f,x): f=K+f; os.makedirs(os.path.dirname(f),exist_ok=True); open(f,'w',newline='').write(x)
def path(a): return glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0][len(W):]
h=open(W+'rebuild/include/engine/CPersistContext.h',newline='').read(); n=open(os.environ['L']+'/kit_USED4/hdr/engine/CPersistContext.h').read()
q=n.replace('The functions that expand it stay speed code.\n','The functions that expand it stay speed code.\n// Transfer<T>(T&) and TransferVector<T> stand twice in this block, above and here: a change to one body has to be made in the other too.\n'); assert q!=n
for x in ('#ifdef FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE_ETUTORIALCATEGORY\nFABLE_CPERSISTCONTEXT_TRANSFER_SIZE(ETutorialCategory)\n#endif\n',', ETutorialCategory 0x00452045'): assert q.count(x)==1; q=q.replace(x,'')   # comes with 0x006773F0 in C_USED_4B
put('rebuild/include/engine/CPersistContext.h',q if '\r\n' not in h else q.replace('\n','\r\n'))
CALL={'B':'CPersistTraits<bool>::TransferBinaryIn 0x00403EB0, CDataOutputStream::WriteEBOOL 0x00993E30','L':'CPersistTraits<long>::TransferBinaryIn 0x0040FE60, CDataOutputStream::WriteSLONG 0x00993EB0',
'F':'CPersistTraits<float>::TransferBinaryIn 0x0040EFB0, CDataOutputStream::WriteFloat 0x00993EE0','D':'CDefString::TransferBinaryIn 0x0044FC00, CDataOutputStream::WriteSLONG 0x00993EB0',
'E':'CPersistTraits<ETutorialCategory>::TransferBinaryIn 0x0040FEF0, CDataOutputStream::WriteSLONG 0x00993EB0','V':'GFSerialiseVectorBinaryIn<long> 0x00466AA7, GFSerialiseVectorBinaryOut<long> 0x00466A75'}
KEEPL={'006773f0':['Name:'],'006bc290':['Callers:','Identity:'],'0077ce00':['Name'],'007b5740':['Name:'],'007e81b0':['Name:']}
import members
MORE={'0077ce00':'// Name: the class table of CHighlightItemDef (RTTI) has this member at this address; Ego_r.pdb has the same name.\n','007b7d20':'// Name: the class table of COverheadDisplayDef (RTTI) has this member at this address.\n'}
for a in tr.R:
    if a=='006773f0': continue   # kit C_USED_4B
    old=tr.head(a).replace('\r',''); H=[l for l in old.split('\n') if l.startswith('//')]; M=members.table(a); kinds=[]; [kinds.append(k) for _,k in M if k not in kinds]
    t=re.sub(r' \(run flag.*?\)$','',H[0])+'\n'; t+=[l for l in H if l.startswith('// Leaf:')][0]+'\n'+[l for l in H if l.startswith('// Retail:')][0]+'\n'
    if t.startswith('// CActionUseDef'): t=t.replace('(a def-string table position),\n','(a def-string table position), SnapToActionPoint, IgnoreActionPoints and TutorialCategory\n',1)
    for w in KEEPL.get(a,[]): t+=''.join(l+'\n' for l in H if l.startswith('// '+w) and ('Name' not in w or 'Naming' not in l))
    t+=MORE.get(a,'')
    base='CTavernGameDef::Transfer 0x004ED472, CPersistContext::TransferVectorOfSubComponents<CShoveHaPennyRegionDef> 0x007D2740, ' if a=='007d0a40' else ''
    c=sorted({x for k in kinds for x in CALL[k].split(', ')},key=lambda x:x.split()[-1])
    t+='// Callees: %sCPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,\n//   %s.\n'%(base,',\n//   '.join(', '.join(c[i:i+2]) for i in range(0,len(c),2)))
    t+='// Shape: each member runs CPersistContext::Transfer(value) of the shared header, expanded in place: the check, then mode 2 loads through the traits and mode 3 saves.\n'
    x=tr.text(a,'E'); put(path(a),t+x); print(a,len(old.split('\n')),'->',len((t+x).split('\n')))
b=open(os.environ['L']+'/kit_USED4/o/00676be0_new2.cpp').read(); i=b.index('// The three size-mode specializations'); j=b.index('// Naming (NF491'); 
b=b[:i]+"// The header switch FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE gives the copies for long, float and CDefString the form of their homes. The readers of CPersistTraits have their body in\n//   sight: without it VC7.1 keeps the store of the traits' zero value, which Fable.exe does not have here, nor in 0x00676AF0 (float).\n"+b[j:]; put(path('00676be0'),b)
put(path('00676ad0'),'''// CPersistTraits<CThingComponentSet>::~CPersistTraits() -- ends the default set the traits hold: its entries go back with delete[], the pointer and the size byte become 0
// Leaf: ??1?$CPersistTraits@VCThingComponentSet@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00676AD0, 26 bytes, thiscall; nothing in Fable.exe calls it, the Transfer functions expand it.
// Name: FableWin.pdb has it in thing_base_def.obj, the object of CThingBaseDef::Transfer 0x00676BE0. In Fable.exe it stands right before that function, between the other members
//   of these traits: TransferBinaryIn 0x00676A60, TransferBinaryOut 0x00676A80, the constructor 0x00676AC0 and the Transfer bodies 0x00676AF0..0x00676B90.
//   ~CThingComponentSet itself, with the same bytes, is 0x00450BA0.
// Callee: operator delete[] 0x00BFEB1C.
// Option S thin row: VC7.1 writes the function in the object of 0x00676BE0, included below; no code of its own.
#include "../src/compiled/00/67/CThingBaseDef_Transfer_00676be0.cpp"
''')
