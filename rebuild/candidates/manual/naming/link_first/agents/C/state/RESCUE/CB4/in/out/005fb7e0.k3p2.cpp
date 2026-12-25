// protected: void __thiscall CTCInventoryMap::ConstructRegionDescriptionMapKeys(class NUISystem::CComponent *, class CRegion &, bool)
// Leaf: ?ConstructRegionDescriptionMapKeys@CTCInventoryMap@@IAEXPAVCComponent@NUISystem@@AAVCRegion@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FB7E0.
// CTCInventoryMap::ConstructRegionDescriptionMapKeys(NUISystem::CComponent* parent, CRegion& region, bool pc) -- creates the map-keys container component (PC or console layout) and adds it under the parent
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail 0x005FB7E0, 272 bytes (+ int3), `ret 0Ch`, esp frame (speed TU); `this` and `region` are unused (the
// retail body keeps only the container part: an unused CWideString local and the UI misc-things def fetch survive).
// Callees: CManager::GetInstance 0x0041E5F2 (__fastcall), CWideString() 0x0099AED0 / ~CWideString
// 0x0099B510, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CGameDefinitionManager::Get
// 0x0044C6B0 (__fastcall), CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString&, long) const
// 0x009AD390 (manifest "COptimisedPrimitive::ActualToUniqueIndex" is propagated), CDefinitionManager::GetDef<T>
// (long, CDefPointer<T>*) 0x0042B312, CManager::CreateComponent(const CCharString&, bool) 0x0041DB1D,
// CCountedPointer<CComponent>::Reset(CComponent*) 0x00429C6F, the parent's virtual slot 59 (+0xEC, AddChild(const
// CCountedPointer<CComponent>&)), operator delete 0x00BFE9BC (the count block).
// Shape: the class name converts implicitly (built first, then re-addressed with `lea`); the container is an if/else
// of two complete Reset(CreateComponent(...)) statements whose implicit CCharString temporaries live in the dead `pc`
// argument slot, tail-merged by VC7.1 after the literal push; the counted pointer's inline destructor releases the
// count block ({refs, __fastcall destroy, object}) and zeroes both words; the def pointer releases through the
// pointee's inline Release() (ecx) with no zero store.
// Pick-any (NF361): engine/CCountedPointer.h size-body opt-ins (NF352; Fidelity: scaffolding, not retail): the out-of-line
//   CCountedPointer<NUISystem::CComponent>::Reset copy takes owner 0x00429C6F's optimize("s", on) body, and the ReleaseData copy it calls owner 0x004291DE's.
#define FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RELEASEDATA_SIZE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY
#include "fable_compiler.h"
void ReleaseDef_s7(void* def);   // stand-in: the def's release (count decrement, Destroy on zero)
class CCharString { public:
    void* m_pStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
class CWideString { public:
    void* m_pStringData;
    CWideString();                                     // 0x0099AED0
    ~CWideString();                                    // 0x0099B510
};
void operator delete(void* p);                         // 0x00BFE9BC

static FABLE_FORCEINLINE bool DecRefToZero(long& count) { return --count == 0; }
class CDefPointeeBase { public:
    virtual void v00();
    virtual void Destroy();                            // slot 1
    long m_refCount;                                   // +0x04
    void Release()
    {
        if (DecRefToZero(m_refCount))
            Destroy();
    }
};
// agentNF15: the pointee is held non-const whatever T is (engine/CDefPointer.h stores CDefPointeeBase*), so the
//   CDefPointer<const T> out slots of the const def lookups keep the landed member code.
template <class T> struct CDefNonConst { typedef T Type; };
template <class T> struct CDefNonConst<const T> { typedef T Type; };
template <class T> class CDefPointer { public:
    typename CDefNonConst<T>::Type* Object;
    CDefPointer() : Object(0) {}
    ~CDefPointer()
    {
        if (Object)
            Object->Release();
    }
};
namespace NUISystem { class CUIMiscThingsDef : public CDefPointeeBase { public:}; }
using NUISystem::CUIMiscThingsDef;
class CDefinitionManager { public:
    long GetGlobalIndexFromClassIndex(const CCharString& className, long classIndex) const;   // 0x009AD390
    template <class T> bool GetDef(long globalIndex, CDefPointer<const T>* out) const;         // 0x0042B312 GetDef<NUISystem::CUIMiscThingsDef> (Ego_r.pdb)
};
void* FindDef_s7r_0();
long TmplSink_s7_0(const void* self, long seen);   // stand-in: the work FindDef_s7r_0 does (outside the bytes graded here)
#pragma auto_inline(off)
// Same-TU stand-in for the FindDef_s7r_0 instantiation (template bodies are compiled in the caller's TU): reads the const-reference
// arguments (not the empty tags), stores the out pointers, lets no argument escape.
__declspec(noinline) void* FindDef_s7r_0()
{
    long r = TmplSink_s7_0(0, 0);
    return (void*)r;
}
#pragma auto_inline(on)
#pragma auto_inline(off)
// Same-TU body of GetDef (retail instantiates it in this TU): fetch the def, then assign it to the out pointer the way
// CDefPointer::operator= does (read the old pointer, release it when different, store the new one).
template <> inline __declspec(noinline) bool CDefinitionManager::GetDef<NUISystem::CUIMiscThingsDef>(long p0, CDefPointer<const NUISystem::CUIMiscThingsDef>* out) const
{
    void* def = FindDef_s7r_0();
    if (!def)
        return false;
    void* old = *(void**)out;
    if (old != def) {
        if (old)
            ReleaseDef_s7(old);
        *(void**)out = def;
    }
    return true;
}
#pragma auto_inline(on)
class CGameDefinitionManager : public CDefinitionManager { public:
    static CGameDefinitionManager& __fastcall Get();   // 0x0044C6B0
};

#include "engine/CCountedPointer.h"

namespace NUISystem {
class CComponent { public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void AddChild(const CCountedPointer<CComponent>& child);   // slot 59 (+0xEC)
};
class CManager { public:
    CComponent* CreateComponent(const CCharString& definition, bool b);   // 0x0041DB1D
    static CManager* __fastcall GetInstance();                      // 0x0041E5F2 ?GetInstance@CManager@NUISystem@@SIPAV12@XZ
};
}
class CRegion;

class CTCInventoryMap { public:
protected:
    void ConstructRegionDescriptionMapKeys(NUISystem::CComponent* parent, CRegion& region, bool pc);   // NF35: Ego_r + FableWin access/const spelling (see the Leaf line)
public:
};

void CTCInventoryMap::ConstructRegionDescriptionMapKeys(NUISystem::CComponent* parent, CRegion& region, bool pc)
{
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    CWideString text;
    CDefPointer<const CUIMiscThingsDef> miscDef;
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CGameDefinitionManager::Get().GetDef(index, &miscDef);
    CCountedPointer<NUISystem::CComponent> container;
    if (pc)
        container.Reset(manager->CreateComponent("PC_MAP_KEYS_CONTAINER", false));
    else
        container.Reset(manager->CreateComponent("UI_MAP_KEYS_CONTAINER", false));
    parent->AddChild(container);
}
