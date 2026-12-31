# 00a16d70 = ??1CNavQuadTreeMap@@QAE@XZ, thin row of 00a17480 like its neighbour 00a16d50
import sys; sys.path.insert(0,'.')
from hd import new
new('w/06','00a16d70','''// CNavQuadTreeMap::~CNavQuadTreeMap() -- the compiler's own destructor: the section name, then the counted quad-tree pointer
// Leaf: ??1CNavQuadTreeMap@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A16D70, 61 bytes. Callees: CCharString::~CCharString 0x0099EAE0 on +0x1C, operator delete 0x00BFE9BC on the count block at +4.
// Name: FableWin.pdb 0x031C5BB0; the constructor 0x00A16D50 stands in front of it, as in FableWin (0x031C5B40). The layout is CNavQuadTreeMap of Ego_r.pdb
//   (CCountedPointer at +0, CCharString at +0x1C). Unreferenced in retail. Was the stand-in CCountedRecord_00a16d70.
// Unit (Option S): the compiler writes this destructor and it has no text of its own. The unit of 0x00A17480 emits it.
#include "../src/compiled/00/a1/stdlistCNavQuadTreeMap_insert_00a17480.cpp"
''')
