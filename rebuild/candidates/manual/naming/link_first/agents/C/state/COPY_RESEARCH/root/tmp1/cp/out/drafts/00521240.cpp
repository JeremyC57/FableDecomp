// CThingManager::LoadEntitiesBinary(CMemoryDataInputStream& stream, long serialiseVersionNumber, long levelBeingLoaded, const set<CCharString>& sectionNames, CASuspendableProcess* process, long loadMode, vector<CThing*>& loadedThings) -- read the section count; for each section read its name and size-prefixed block and, when the name (or the load-all section name) is wanted, load size-prefixed entity blocks through LoadSingleThing until a zero size, suspending the process every tick interval; finally suspend once more and activate the loaded things
// Leaf: ?LoadEntitiesBinary@CThingManager@@QAEXAAVCMemoryDataInputStream@@JJABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@PAVCASuspendableProcess@@JAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@4@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00521240, 937 bytes, `ret 0x1c`. FableWin.pdb spelling above.
// Callees: CCharString operator=(const char*) 0x0099EFE0 / operator=(const CCharString&) 0x0099EFB0 / copy 0x0099EC30 /
//   (const char*, long) 0x0099EBF0 / dtor 0x0099EAE0; CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 /
//   SetPositionAssumeWithinSourceChunk 0x00993C10; virtual GetPosition (slot 2) / ReadNullTerminatedString (slot 6);
//   CMemoryDataInputStream(const void*, unsigned long) 0x00994930 / ~CMemoryDataInputStream 0x00993B10;
//   set<CCharString>'s _Rb_tree::_M_find 0x004B9370 (visible in stlport/fable_map.h) -> CBasicString<char>::operator< 0x00429950
//   (same-TU body, as landed); __fastcall NProgressDisplay::DisplayProgress 0x009E9F40; CPersistContext(CMemoryDataInputStream&,
//   bool) 0x009BAE30; CThingManager::LoadSingleThing 0x0051FD80; vector<CThing*>::_M_insert_overflow 0x00436AC0 (visible in
//   stlport/fable_containers.h); CASuspendableProcess slot 2 SuspendSuspendableProcess (pure; CSuspendableProcessMicrothread 0x00A44840);
//   CThingManager::ActivateAfterLoading 0x0051E5A0; malloc 0x00BFEA0E / free 0x00BFEA14 (in the _M_insert_overflow body).
// Inline: CDataInputStream::Read / ReadULONG / ReadSLONG, CMemoryDataInputStream::ReadConstData and the static
//   CLevelLoader::GetLoadAllSectionName (a by-value copy of the "XXX_ALL" CCharString 0x013BAB08; the copy is built in the
//   return slot, so the find argument is `lea`d, not taken from the copy ctor's eax).
// Layout: retail CThingManager SerialiseVersionNumber +0xd8, LevelBeingLoaded +0xdc, CurrentSectionName +0xe0 (the
//   last three Ego_r members, in PDB order); CDataInputStream/CMemoryDataInputStream as engine/*.h (StreamSource +0x18,
//   0x1c bytes); CPersistContext 0x2c bytes (Ego_r). Vtable order from retail 0x0123675C and 0x0129D428.
// Shape: the visible bodies of _M_find and _M_insert_overflow (both called) let VC7.1 keep the set header in esi across both
//   lookups and pack the empty __true_type temporary with retail's frame (0x94); the statement order of the opening
//   stores is retail's schedule (interval, the two members, hasProcess, ticks).
// NF188 (2026-11-20, q4251): the row-local CDataInputStream / CMemoryDataInputStream models (a user-declared destructor that
//   bound a CMemoryDataInputStream dtor spelling at 0x00993B10) are replaced by the shared engine/CDataInputStream.h /
//   engine/CMemoryDataInputStream.h classes, whose compiler-generated destructor calls ~CDataStream 0x00993B10 directly
//   (??1CDataStream@@UAE@XZ, Ego_r.pdb 0x00AFBBB0 + FableWin.pdb 0x03080440; engine/CDataInputStream.h retry11a note).
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)
#include <new>

template <class T> class CBasicString {
public:
    T* m_pData;
    FABLE_FORCEINLINE long Compare(const CBasicString& other) const
    {
        const T* b = other.m_pData;
        const T* a = m_pData;
        for (;;) {
            if (*a == 0 && *b == 0)
                return 0;
            if (*a < *b)
                return -1;
            if (*a > *b)
                return 1;
            ++a;
            ++b;
        }
    }
    bool operator<(const CBasicString& other) const;   // 0x00429950
};
#pragma auto_inline(off)
template <class T> __declspec(noinline) bool CBasicString<T>::operator<(const CBasicString& other) const
{
    return Compare(other) < 0;
}
#pragma auto_inline(on)
class CCharStringData {
public:
    CBasicString<char> Data;
};
class CCharString {
public:
    CCharStringData* PStringData;
    bool operator<(const CCharString& other) const
    {
        if (other.PStringData == PStringData)
            return false;
        if (PStringData == 0)
            return true;
        if (other.PStringData == 0)
            return false;
        return PStringData->Data < other.PStringData->Data;
    }
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
    const CCharString& operator=(const char* text);     // 0x0099EFE0
};
class CWideString;
class CThing;

// Inline-budget: FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE (shared header) -- retail calls 0x00436AC0 at the push_back; without it VC7.1 expands it (1069 v 937 bytes)
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // 0x00436AC0, called in retail
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "stlport/fable_map.h"

#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
class CASuspendableProcess {
public:
    virtual ~CASuspendableProcess();
    virtual void RunSuspendableProcess() = 0;
    virtual bool SuspendSuspendableProcess() = 0;       // slot 2 (+0x08)
    virtual void Restart() = 0;
    virtual void SuspendableProcess();
};
class CPersistContext {                                 // 0x2c bytes
public:
    unsigned char _body[0x2c];
    CPersistContext(CMemoryDataInputStream& stream, bool binary);   // 0x009BAE30
};
namespace NProgressDisplay {
void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b);   // 0x009E9F40
}
extern unsigned long g_LoadTickInterval;                // 0x01375714
class CLevelLoader {
public:
    static CCharString LoadAllSectionName;                 // 0x013BAB08 ("XXX_ALL"; was g_CCharString_013bab08)
    static CCharString __fastcall GetLoadAllSectionName() { return LoadAllSectionName; }
};

class CThingManager {
public:
    unsigned char _pad00[0xd8];
    long          SerialiseVersionNumber;               // +0xd8
    long          LevelBeingLoaded;                     // +0xdc
    CCharString   CurrentSectionName;                   // +0xe0
    void LoadEntitiesBinary(CMemoryDataInputStream& stream, long serialiseVersionNumber, long levelBeingLoaded,
                            const std::set<CCharString>& sectionNames, CASuspendableProcess* process, long loadMode,
                            std::vector<CThing*>& loadedThings);
private:
    CThing* LoadSingleThing(CPersistContext& context, long loadMode);   // 0x0051FD80
    void ActivateAfterLoading(long level);              // 0x0051E5A0
};

void CThingManager::LoadEntitiesBinary(CMemoryDataInputStream& stream, long serialiseVersionNumber, long levelBeingLoaded,
                                       const std::set<CCharString>& sectionNames, CASuspendableProcess* process,
                                       long loadMode, std::vector<CThing*>& loadedThings)
{
    unsigned long interval = g_LoadTickInterval;
    SerialiseVersionNumber = serialiseVersionNumber;
    LevelBeingLoaded = levelBeingLoaded;
    bool hasProcess = process != 0;
    unsigned long ticks = 0;
    CurrentSectionName = "";
    unsigned long sectionCount = stream.ReadULONG();
    long entitySize;
    for (unsigned long i = 0; i < sectionCount; ++i) {
        CCharString sectionName = stream.ReadNullTerminatedString();
        long sectionSize = stream.ReadSLONG();
        CMemoryDataInputStream section(stream.ReadConstData(sectionSize), sectionSize);
        if (sectionNames.find(sectionName) != sectionNames.end()
            || sectionNames.find(CLevelLoader::GetLoadAllSectionName()) != sectionNames.end()) {
            CurrentSectionName = sectionName;
            for (;;) {
                entitySize = section.ReadSLONG();
                if (!entitySize)
                    break;
                NProgressDisplay::DisplayProgress("Loading entities from script", -1.0f, false, false);
                CMemoryDataInputStream entity(section.ReadConstData(entitySize), entitySize);
                CPersistContext context(entity, true);
                CThing* thing = LoadSingleThing(context, loadMode);
                if (thing)
                    loadedThings.push_back(thing);
                if (++ticks >= interval) {
                    ticks = 0;
                    if (hasProcess)
                        process->SuspendSuspendableProcess();
                }
            }
        }
    }
    if (process)
        process->SuspendSuspendableProcess();
    ActivateAfterLoading(levelBeingLoaded);
}