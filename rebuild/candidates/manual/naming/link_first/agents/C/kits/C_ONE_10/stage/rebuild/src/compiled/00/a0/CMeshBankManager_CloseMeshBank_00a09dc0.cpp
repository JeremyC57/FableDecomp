// CMeshBankManager::CloseMeshBank(CCountedPointer<CMeshDataBank> bank) -- find the open mesh bank whose bank handle equals this bank's and erase its info record from the list; the by-value bank pointer is released on exit
// Leaf: ?CloseMeshBank@CMeshBankManager@@QAEXV?$CCountedPointer@VCMeshDataBank@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A09DC0, 162 bytes, `ret 8`. The catalog label "CGraphicBankManager::CloseGraphicBank"
//   is propagated from the byte-twin 0x009F8290: this body walks the list at +8 whose records hold the handle at +0
//   (node+8), i.e. Ego_r.pdb CMeshBankManager::MeshDataBanks of CMeshDataBankInfo; its caller 0x0042DD94 runs it on the
//   system record's mesh manager (+0x74).
// Callees: CBankFile::GetBankHandle() @ 0x009CBA40 (CCharString by value), Compare @ 0x00411570 (`__fastcall`, inside the
//   inlined CCharString ==), CCharString::~CCharString @ 0x0099EAE0, list<CMeshDataBankInfo>::erase(iterator) @
//   0x00A0A650, operator delete @ 0x00BFE9BC (the argument's count block).
// Layout: Ego_r.pdb CMeshBankManager {vptr, +4 (unnamed base word), MeshDataBanks +8} (retail list = sentinel
//   pointer); CMeshDataBankInfo {BankHandle +0, MeshDataBank +4}.
// Shape: identical to CloseGraphicBank 0x009F8290 (same source shape, different record offsets).
class CCharStringData { public:
    const char*   m_pData;                         // +0x00
    unsigned long m_length;                        // +0x04
};
template <class T> class CBasicString { public:                       // Ego_r.pdb: the string base of CCharString (data and inline comparisons)
    CCharStringData* PStringData;
protected:
    static long __fastcall Compare(const T* a, const T* b);   // 0x00411570 (Ego_r.pdb ?Compare@?$CBasicString@D@@KIJPBD0@Z, protected static)
public:
    bool SameText(const CBasicString& other) const
    {
        if (PStringData->m_length != other.PStringData->m_length)
            return false;
        return Compare(PStringData->m_pData, other.PStringData->m_pData) == 0;
    }
};

class CCharString : public CBasicString<char> { public:
    ~CCharString();                                // 0x0099EAE0
    bool operator==(const CCharString& other) const
    {
        if (PStringData == other.PStringData)
            return true;
        if (PStringData && other.PStringData)
            return SameText(other);
        return false;
    }
};

class CBankFile { public:
    CCharString GetBankHandle() const;                   // 0x009CBA40
};
class CMeshDataBank : public CBankFile { public: };

template <class T> class CCountedPointer { public:        // {Data, Info}; Info = {count, destroy(object in ecx), object}
    struct SInfo {
        long m_references;
        void (__fastcall* m_pfnDestroy)(T*);
        T*   m_pObject;
    };
    T*     Data;
    SInfo* Info;
    T* operator->() const { return Data; }
    ~CCountedPointer()
    {
        if (Info) {
            if (--Info->m_references == 0) {
                Info->m_pfnDestroy(Info->m_pObject);
                delete Info;
            }
        }
    }
};

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
#include "stlport/fable_containers.h"



class CMeshBankManager { public:
    class CMeshDataBankInfo { public:
        CCharString   BankHandle;                      // +0x00
        CCountedPointer<CMeshDataBank> MeshDataBank;   // +0x04
    };
    virtual void v00();
    unsigned char         _base04[4];              // +0x04 (unnamed in the PDB layout)
    std::list<CMeshDataBankInfo> MeshDataBanks;           // +0x08
    void CloseMeshBank(CCountedPointer<CMeshDataBank> bank);
};

void CMeshBankManager::CloseMeshBank(CCountedPointer<CMeshDataBank> bank)
{
    for (std::list<CMeshDataBankInfo>::iterator it = MeshDataBanks.begin(); it != MeshDataBanks.end(); ++it) {
        if (it->BankHandle == bank->GetBankHandle()) {
            MeshDataBanks.erase(it);
            break;
        }
    }
}