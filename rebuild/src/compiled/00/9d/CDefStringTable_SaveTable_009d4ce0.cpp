// CDefStringTable::SaveTable(bool lock) -- unless the table is locked, write it to its file through a file stream; when asked to lock, also clear the string map and mark the table locked
// Leaf: ?SaveTable@CDefStringTable@@QAEX_N@Z
// Naming wave 26 (family fdos): ??0CFileDataOutputStream@@QAE@AAVCAFile@@@Z 0x00994400 (Ego_r.pdb + FableWin.pdb; c693 queue) takes the
//   file by reference; CDiskFileWin32 derives from CAFile (RTTI 0x0122D06C). Was CFileDataOutputStream(CDiskFileWin32*).
// Naming (naming wave 24): Ego_r.pdb / FableWin.pdb ?SaveTable@CDefStringTable@@QAEX_N@Z -- the PDB member order GetString /
//   GetStringAsCharArray / GetStringCRC / ReadTable / LoadTable / SaveTable is retail 0x009D49B0 / 49F0 / 4A20 / 4AB0 / 4C30 / 4CE0
//   (labels_chunk691); its caller CScriptDefinitionManager::InitAndCompile 0x00CD3F50 already binds it. Was landed as SaveBinary.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D4CE0, length 200 bytes (+ int3 padding), `ret 4`.
// Callees: CBaseClassNonCopyable ctor @ 0x0099A2F0 / dtor @ 0x0099A300, CWideString::CWideString() @ 0x0099AED0 / ~CWideString
// @ 0x0099B510, CDiskFileWin32::Open(const CWideString&, FileAccessType, ulong) @ 0x0099A6A0 (write access 4, flags 4),
// CDiskFileWin32::Close @ 0x0099A920, CFileDataOutputStream::CFileDataOutputStream(CAFile*) @ 0x00994400 and its dtor
// @ 0x00994430 (catalog "~CFileDataInputStream"), CDefStringTable::WriteTable(CDataOutputStream*) @ 0x009D4A50, the
// map's STLport `_Rb_tree::_M_erase(node)` @ 0x0043020A (catalog "LTextTreeWalkThrough::BuildTreeArray", a shared
// COMDAT body).
// Layout: retail CDefStringTable = Ego_r.pdb with a 12-byte STLport map {header node +0, node count +4, comparator},
// TableFilename +0x30, Locked +0x34 (PDB +0x38/+0x3c). STLport header node: color +0, parent (root) +4, left +8,
// right +0xc. The local CDiskFileWin32 is the engine/CDiskFileWin32.h layout with its virtual Open/Close (as in
// LoadTable 0x009D4C30).
// Shape: the lock branch is the inlined STLport `map::clear()` (`if (count) { _M_erase(root); leftmost = header;
// root = 0; rightmost = header; count = 0; }`, the header re-read after each store) and then the Locked store, all
// before the stream's and the file's inline destructors.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
class CCharString;
namespace std { template <class T0> struct _Select1st; }
namespace std { template <class T0> struct less; }
namespace std { template <class T0> class allocator; }
namespace std { template <class T0, class T1, class T2, class T3, class T4> class _Rb_tree; }
namespace std { template <class T0, class T1> struct pair; }
class CCharString;
namespace std { template <class T0> struct _Rb_tree_node; }
bool __fastcall PathExists(const CWideString& path);   // 0x00999230
struct CFileDataOutputStream {                     // 0xc bytes
    void* m_pFile;
    long m_position;
    CFileDataOutputStream(CAFile& file);           // 0x00994400
    virtual ~CFileDataOutputStream();                      // 0x00994430
};

namespace std { template <> struct _Rb_tree_node<std::pair<CCharString const, long> > {
    long Color;                                    // +0x00
    std::_Rb_tree_node<std::pair<CCharString const, long> >* Parent;                           // +0x04
    std::_Rb_tree_node<std::pair<CCharString const, long> >* Left;                             // +0x08
    std::_Rb_tree_node<std::pair<CCharString const, long> >* Right;                            // +0x0c
}; }
class CDefStringTable; namespace std { template <> class _Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, long> > > { public:                                // STLport map<CCharString, long>
    std::_Rb_tree_node<std::pair<CCharString const, long> >* Header;                           // +0x00 (_STLP_alloc_proxy data)
    unsigned long NodeCount;                       // +0x04
    unsigned long Compare;                         // +0x08 empty less<> padded
    friend class CDefStringTable; private: void _M_erase(std::_Rb_tree_node<std::pair<CCharString const, long> >* node); public:                 // 0x0043020A _M_erase
    void clear();
}; }

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x009D4A50 ?WriteTable@CDefStringTable@@QBEXAAVCDataOutputStream@@@Z (was ?WriteTable@CDefStringTable@@QAEXPAUCFileDataOutputStream@@@Z)
class CDataOutputStream;
class CDefStringTable {
public:
    std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, long> > > StringMap;                          // +0x00
    unsigned char _pad[0x24];                      // StringStream, StringCount, SharedCount, RandomID
    CWideString TableFilename;                     // +0x30
    bool Locked;                                   // +0x34
    bool ReadOnly;                                 // +0x35
    void WriteTable(CDataOutputStream&) const;   // 0x009D4A50
    void SaveTable(bool lock);
};

typedef std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, long> > > CNameTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
inline void CNameTree::clear()                      // expanded below; its home 0x0043027A is built for size
{
    if (NodeCount != 0) {
        _M_erase(Header->Parent);
        Header->Left = Header;
        Header->Parent = 0;
        Header->Right = Header;
        NodeCount = 0;
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

void CDefStringTable::SaveTable(bool lock)
{
    if (!Locked) {
        CDiskFileWin32 file;
        file.Open(TableFilename, FILE_ACCESS_CREATE, 4);
        CFileDataOutputStream stream(file);
        WriteTable(*reinterpret_cast<CDataOutputStream*>(&stream));
        if (lock) {
            StringMap.clear();
            Locked = true;
        }
    }
}