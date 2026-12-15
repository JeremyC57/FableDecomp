// CDefinitionManager::LoadDef(unsigned long globalIndex) -- make sure instantiated def `globalIndex` is loaded: an already-loaded def is only touched in the resource list; otherwise decompress its data, create it through its class's factory, load and persist it from the stream, size it and add it to the resource list (with progress markers)
// Leaf: ?LoadDef@CDefinitionManager@@IBEXK@Z
// NF539 (2026-11-30; item 3, F537-7): the row-local CResourceList::AddResource respelled from the untabled pointer stand-in
//   ?AddResource@CResourceList@@QAEXPAVCResource@@@Z to its self, Ego_r.pdb / FableWin.pdb ?AddResource@CResourceList@@QAEXAAVCResource@@@Z
//   (engine/CResourceList.h; agree_pdb 0x009FBFE0, witness 0x00A6A670), as NF537 S4 did for 0x00A6A540: the same pushed address.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AD6E0, length 524 bytes, `ret 4`.
// Callees: CResource::ListRemove @ 0x009FBFB0, CResource::ListInsert @ 0x009FBF90, CCharString::CCharString(const char*,
//          long) @ 0x0099EBF0, NProgressDisplay::DisplayProgress(const CCharString&, float, bool, bool) @ 0x009E9F40
//          (`__fastcall`, the first bool in dl), CCharString::~CCharString @ 0x0099EAE0, CDataInputStream::CDataInputStream()
//          @ 0x00993B20, CDefinitionManager::DecompressDefinitionData(CMemoryDataInputStream*, ulong) @ 0x009AD5F0,
//          CDefStringTable::GetString(long) @ 0x009D49B0 (the global string table @ 0x013CA828), the class-info lookup
//          @ 0x009AD2E0, CResourceList::MakeFreeSpace @ 0x009FC4F0, CResourceList::FrameEnd @ 0x009FC150,
//          CPersistContext::Init(CMemoryDataInputStream&, bool) @ 0x009BAA30 (Ego_r / FableWin
//          ?Init@CPersistContext@@QAEXAAVCMemoryDataInputStream@@_N@Z: no `this` return, so not a ctor), CResource::SetResourceSize
//          @ 0x009FBF20, CResourceList::AddResource @ 0x009FBFE0, ~CMemoryDataInputStream @ 0x00993B10.
// Layout: CDefinitionManager is a CResourceList at +0 (MakeFreeSpace/FrameEnd/AddResource on `this`), InstantiatedDefs
//   +0xa4 (the landed GetPDefFromGlobalIndex 0x009ADE10), the persist flag byte +0xc0; CInstantiatedDefInfo {ClassName,
//   InstantiationName, ClassIndex, PDef +0xc}; CResource / CResourceList as the landed CLipSyncDataBank::GetLipSyncData
//   0x00A42FC0 (inline Touch); the def's owner/global index at +0x1c/+0x20; CMemoryDataInputStream vtable 0x0123675C.
// Shape: the three progress markers convert their literals to CCharString temporaries before the pushes; the factory
//   result replaces the def pointer by an inline raw assignment (release through the def's inline Release() member --
//   written inline at the use it loads the count back --, null store, store); the class name is a named block-scoped
//   CCharString local (passing the GetString result straight drops the `lea`).
// NF188 (2026-11-20, q4251): the row-local CDataInputStream / CMemoryDataInputStream models (a user-declared destructor that
//   bound a CMemoryDataInputStream dtor spelling at 0x00993B10) are replaced by the shared engine/CDataInputStream.h /
//   engine/CMemoryDataInputStream.h classes, whose compiler-generated destructor calls ~CDataStream 0x00993B10 directly
//   (??1CDataStream@@UAE@XZ, Ego_r.pdb 0x00AFBBB0 + FableWin.pdb 0x03080440; engine/CDataInputStream.h retry11a note).
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);         // 0x0099EBF0
    ~CCharString();                                          // 0x0099EAE0
};
namespace NProgressDisplay {
void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b);   // 0x009E9F40
}

class CResourceList;
class CResource { public:
    virtual void v00();
    long           IVRefCount;                               // +4
    CResourceList* ResourceList;                             // +8
    CResource*     PrevResource;                             // +0xc
    CResource*     NextResource;                             // +0x10
    unsigned long  ResourceSize;                             // +0x14
    unsigned long  LastUsedFrame;                            // +0x18
private:
    void ListRemove();                                       // 0x009FBFB0
public:
private:
    void ListInsert(CResource*a0, CResource*a1);       // 0x009FBF90
public:
    void SetResourceSize(unsigned long size);                // 0x009FBF20
    void Touch();
};
class CResourceList { public:
    long          m_pad0;                                    // +0
    CResource     Head;                                      // +4
    unsigned long ResourceCount;                             // +0x20
    long          AllocatedMemory;                           // +0x24
    long          MaximumMemory;                             // +0x28
    unsigned long CurrentFrame;                              // +0x2c
    bool MakeFreeSpace(unsigned long size);                  // 0x009FC4F0
    void FrameEnd();                                         // 0x009FC150
    void AddResource(CResource& resource);                   // 0x009FBFE0
};
inline void CResource::Touch()
{
    if (ResourceList && LastUsedFrame != ResourceList->CurrentFrame) {
        ListRemove();
        ListInsert(ResourceList->Head.PrevResource, &ResourceList->Head);
        LastUsedFrame = ResourceList->CurrentFrame;
    }
}

#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
class CPersistContext { public:
    unsigned char _body[0x2c];
    void Init(CMemoryDataInputStream& stream, bool binary);  // 0x009BAA30
};

class CDefinitionManager;
class CDefClassBase : public CResource { public:
    CDefinitionManager* Owner;                               // +0x1c
    unsigned long       GlobalIndex;                         // +0x20
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void SetInstantiationName(long name);            // slot 0x2c
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17();
    virtual void Persist(CPersistContext& context);          // slot 0x48
    virtual void v19(); virtual void v20(); virtual void v21();
    virtual void Load(CDataInputStream& stream);             // slot 0x58
    void Release() { if (--IVRefCount == 0) v01(); }
};
struct CDefPointer {
    CDefClassBase* Object;
    CDefPointer& operator=(CDefClassBase* p)
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
        Object = p;
        return *this;
    }
    CDefClassBase* operator->() const { return Object; }
};
struct CInstantiatedDefInfo {
    long          ClassName;                                 // +0x00
    long          InstantiationName;                         // +0x04
    unsigned long ClassIndex;                                // +0x08
    CDefPointer   PDef;                                      // +0x0c
};

class CDefStringTable { public:
    CCharString GetString(long id) const;                    // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)                     // 0x013CA828

class CDefinitionManager : public CResourceList { public:
    class CDefClassInfo { public:                            // CDefinitionManager::CDefClassInfo (Ego_r TPI: Name +0, AllocFunc +4)
        long ClassIndex;                                     // +0x00
        CDefClassBase* (*Create)();                          // +0x04 factory
    };
    unsigned char          _pad30[0xa4 - 0x30];
    CInstantiatedDefInfo** InstantiatedDefs;                 // +0xa4
    unsigned char          _pada8[0xc0 - 0xa8];
    bool                   PersistFlag;                      // +0xc0
protected: void DecompressDefinitionData(CMemoryDataInputStream& stream, unsigned long globalIndex) const; public:   // 0x009AD5F0 (Ego_r + FableWin IBE ... AAV)
    // 0x009AD2E0 (naming kit n05): Ego_r.pdb + FableWin.pdb ?GetPDefClassInfo@CDefinitionManager@@IBEPBVCDefClassInfo@1@ABVCCharString@@@Z
    // (protected const; the landed self there), was the made-up FindClassInfo.
protected: const CDefClassInfo* GetPDefClassInfo(const CCharString& className) const; public:   // 0x009AD2E0
    // Name-fix 2026-11-12: Ego_r.pdb 00b05680 + FableWin.pdb 0305cb30 ?LoadDef@CDefinitionManager@@IBEXK@Z (protected const); the
    //   non-const callees go through const_cast<CDefinitionManager*>(this), which emits no code.
protected:
    void LoadDef(unsigned long globalIndex) const;
};

void CDefinitionManager::LoadDef(unsigned long globalIndex) const
{
    CInstantiatedDefInfo* info = InstantiatedDefs[globalIndex];
    CDefClassBase* def = info->PDef.Object;
    if (def) {
        def->Touch();
        return;
    }
    NProgressDisplay::DisplayProgress("CDefinitionManager::LoadDef 1", -1.0f, false, false);
    CMemoryDataInputStream stream;
    DecompressDefinitionData(stream, globalIndex);
    const CDefClassInfo* classInfo;
    {
        CCharString className = GDefStringTable.GetString(info->ClassName);
        classInfo = GetPDefClassInfo(className);
    }
    if (classInfo) {
        unsigned long size = stream.GetLength() + 0x25;
        const_cast<CDefinitionManager*>(this)->MakeFreeSpace(size);
        const_cast<CDefinitionManager*>(this)->FrameEnd();
        CDefClassBase* created = classInfo->Create();
        info->PDef = created;
        created->SetInstantiationName(info->InstantiationName);
        created->Owner = const_cast<CDefinitionManager*>(this);
        created->GlobalIndex = globalIndex;
        created->Load(stream);
        NProgressDisplay::DisplayProgress("CDefinitionManager::LoadDef 2", -1.0f, false, false);
        CPersistContext context;
        context.Init(stream, PersistFlag);
        info->PDef->Persist(context);
        info->PDef->SetResourceSize(size);
        const_cast<CDefinitionManager*>(this)->AddResource(*info->PDef.Object);
        info->PDef->Touch();
        NProgressDisplay::DisplayProgress("CDefinitionManager::LoadDef 3", -1.0f, false, false);
    }
}