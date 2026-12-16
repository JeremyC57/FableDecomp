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