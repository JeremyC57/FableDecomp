// CBankFileManager::GetAllRetailPaths(set<CWideString>& paths) -- collect the full retail bank file path (base path + retail path) of every registered bank that has one
// Leaf: ?GetAllRetailPaths@CBankFileManager@@AAEXAAV?$set@VCWideString@@U?$less@VCWideString@@@std@@V?$allocator@VCWideString@@@3@@std@@@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_SET, FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
//   Was ?GetAllRetailPaths@CBankFileManager@@AAEXAAV?$set@VCWideString@@@std@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A7A20, 152 bytes, thiscall `ret 4`. PDB (Ego_r): `private: void __fastcall
// CBankFileManager::GetAllRetailPaths(set<CWideString>&)`. Catalog name "RBTree_ForEachNode" (descriptive). No static
// callers (reached from a sibling member through a computed call, or dead in retail).
// Callees: CWideString::GetLength() const @ 0x0099B220, operator+(const CWideString&, const CWideString&) @ 0x0099BE70
// (__fastcall: result in ecx, BasePath in edx, the retail path pushed), set<CWideString>::insert -> _M_t.insert_unique
// @ 0x009AAEB0 (this chunk), ~CWideString @ 0x0099B510.
// Layout: Ego_r.pdb CBankFileManager (Banks map<CCharString, CBankInfo> +0x04, BasePath +0x24); CBankInfo (PDB, 20 bytes):
// DevBankFilePath +0, RetailBankFilePath +4, DevHeaderFilePath +8, RetailHeaderFilePath +0xC, RegisteredBank +0x10.
// Shape: `for (it = Banks.begin(); it != Banks.end(); ++it) if (it->second.RetailBankFilePath.GetLength())
// paths.insert(BasePath + it->second.RetailBankFilePath);` -- STLport's _M_increment is inlined, end() (the header) is
// re-read at the bottom test; the operator+ temporary is homed in the dead `paths` argument slot and insert's
// pair<iterator, bool> result lands in the 8-byte frame.
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
class CWideString {
public:
    void* PStringData;                                      // +0x00
    CWideString(const CWideString& other);                  // 0x0099B720
    ~CWideString();                                         // 0x0099B510
    long GetLength() const;                                 // 0x0099B220
};
CWideString __fastcall operator+(const CWideString& a, const CWideString& b);   // 0x0099BE70

class CCharString {
public:
    void* PStringData;                                      // +0x00
};
class CBankFile;



#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0

class CBankFileManager : public CBaseClass {                // vtable 0x0129B018
public:
    class CBankInfo {                                       // PDB: 20 bytes
    public:
        CWideString DevBankFilePath;                        // +0x00
        CWideString RetailBankFilePath;                     // +0x04
        CWideString DevHeaderFilePath;                      // +0x08
        CWideString RetailHeaderFilePath;                   // +0x0c
        CBankFile*  RegisteredBank;                         // +0x10
    };
    std::map<CCharString, CBankInfo> Banks;                // +0x04
    void*                             RetailBanks;          // +0x10 (list<CCountedPointer<NBankFileManager::CRetailBank> >)
    bool                              UsingRetailBanks;     // +0x14
    std::map<CCharString, CCharString> BankAliasMap;       // +0x18
    CWideString                       BasePath;             // +0x24
    std::set<CWideString>            CreatedRetailBanks;   // +0x28
    unsigned long                     FileVersion;          // +0x34
private:
    void GetAllRetailPaths(std::set<CWideString>& paths);
};

void CBankFileManager::GetAllRetailPaths(std::set<CWideString>& paths)
{
    for (std::map<CCharString, CBankInfo>::iterator it = Banks.begin(); it != Banks.end(); ++it) {
        if (it->second.RetailBankFilePath.GetLength())
            paths.insert(BasePath + it->second.RetailBankFilePath);
    }
}