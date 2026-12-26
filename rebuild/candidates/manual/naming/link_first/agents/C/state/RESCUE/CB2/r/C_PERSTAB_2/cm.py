import glob,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PERSTAB_2/e/'
def land(a): return open(glob.glob('src/compiled/00/61/*_%s.cpp'%a)[0]).read()
def body(a):
    t=open(R+a+'.cpp').read().split('\n'); i=next(k for k,l in enumerate(t) if not l.startswith('//')); return '\n'.join(t[i:]), next(l for l in t if l.startswith('// Leaf:'))
W={}
def put(a,c): b,l=body(a); W[a]=c.replace('@LEAF@',l)+b
put('006193b0','''// CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::Resize(long size) -- resizes the transferred vector, new markers default-constructed
@LEAF@
// Retail: Fable.exe (TLC, VC7.1) @ 0x006193B0, 103 bytes, `ret 4`. Slot 1 of the class table 0x01257164 (RTTI .?AV?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@).
// Callees: vector<CUIMiniMapMarker>::resize(size_type, const T&) 0x00619050, CCharString::CCharString(const char*, long) 0x0099EBF0 on "" 0x0122D70E, ~CCharString 0x0099EAE0.
// Shape: the two-argument resize called directly with a default marker, so the TransVector load (+0x04) comes after the argument pushes; only the marker's string is destroyed afterwards.
// Class (account C, 2026-12-26): on engine/CPersistContext_TransferableVector.h and engine/CTCInventoryMap.h, without its own copies of the classes.
''')
put('00619220','''// std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(size_type) -- the one-argument form: new markers default-constructed
@LEAF@
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619220, 103 bytes, `ret 4`.
// Identity: STLport's `resize(n) { resize(n, T()); }`: `this` is the vector, the two-argument form 0x00619050 takes the count and the default marker by address. Its caller 0x006194A0 reads
//   the vector MiniMapMarkers of CTCInventoryMap; both PDBs have vector<CTCInventoryMap::CUIMiniMapMarker>::resize(unsigned int).
// Callees: vector::resize(size_type, const T&) 0x00619050, CCharString::CCharString(const char*, long) 0x0099EBF0 on "" 0x0122D70E, ~CCharString 0x0099EAE0.
// Class (account C, 2026-12-26): the explicit instantiation of stlport/fable_containers.h on engine/CTCInventoryMap.h; the element was a local record without a name.
''')
put('00619050','''// std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(size_type, const T&) -- erases the tail, or inserts the missing elements at the end (28-byte elements)
@LEAF@
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619050, 105 bytes, `ret 8`.
// Identity: called by 0x00619220 and 0x006193B0 (slot 1 of the class table 0x01257164, RTTI) with a CUIMiniMapMarker; both PDBs have vector<CTCInventoryMap::CUIMiniMapMarker>::resize with two
//   arguments (by value there, as their library has it; STLport's form takes the value by reference: Fable.exe passes its address).
// Callees: vector::erase(iterator, iterator) 0x00616D50, vector::_M_fill_insert 0x00618860.
// Class (account C, 2026-12-26): the explicit instantiation of stlport/fable_containers.h on engine/CTCInventoryMap.h; both classes were local ones.
''')
def edit(a,subs):
    b,l=body(a); c=[]
    for x in land(a).split('\n'):
        if not x.startswith('//'): break
        c.append(x)
    c='\n'.join(c)+'\n'; c=re.sub(r'(?m)^// Leaf:.*$',lambda m:l,c,count=1)
    for o,n in subs: assert o in c,(a,o); c=c.replace(o,n)
    W[a]=c+b
edit('006194a0',[('''// Model: engine/CMemoryDataInputStream.h + reader adapter; CUIMiniMapMarker {Region, UIDefName, Position, GraphicIndex, Angle}
//   is local (no engine header). Speed TU, no pragma: the traits' DefaultVal marker is built with `Region(0), UIDefName("", -1)`
//   and a body that zeroes the rest, which gives retail's `push -1 ; push offset ""` string construction.
''','''// Class (account C, 2026-12-26): on the shared headers (engine/CTCInventoryMap.h, CPersistTraits.h, CMemoryDataInputStream.h), without a local reader; name as in FableWin.pdb.
//   The traits object is built first: its DefaultVal is the class's default marker. Speed-mode file.
''')])
edit('00614620',[('''// Model: engine/CDataOutputStream.h + writer adapter; local CUIMiniMapMarker (no engine header).
''','''// Class (account C, 2026-12-26): on the shared headers (engine/CTCInventoryMap.h, CPersistTraits.h, CDataOutputStream.h), without a local writer; name as in FableWin.pdb.
'''),('''0x00993EB0 (NF197: respelled from the
//   stand-in CDataOutputStreamWriter::WriteLong onto the row's CDataOutputStream class, Ego_r.pdb ?WriteSLONG@CDataOutputStream@@QAEXJ@Z), WriteString''','''0x00993EB0, WriteString''')])
edit('00614700',[('''// Model: engine/CDataOutputStream.h + a methods-only writer adapter; CUIRegionInfo as the landed traits 0x005FA610.
''','''// Class (account C, 2026-12-26): on the shared headers (engine/CTCInventoryMap.h, CPersistTraits.h, CDataOutputStream.h), without a local writer; name as in FableWin.pdb.
''')])
edit('00614af0',[('CMemoryDataInputStream* stream, CUIMiniMapMarker* value','CMemoryDataInputStream& stream, CUIMiniMapMarker& value'),('`*value = CUIMiniMapMarker()`','`value = CUIMiniMapMarker()`')])
for a,t in W.items(): open(R+a+'.cpp','w').write(t); print(a,t.split('\n')[0][:120])
