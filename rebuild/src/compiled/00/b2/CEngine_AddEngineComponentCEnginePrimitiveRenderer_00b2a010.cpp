// CEngine::AddEngineComponent<CEnginePrimitiveRenderer>(CEnginePrimitiveRenderer*, CEnginePrimitiveRenderer*&, unsigned char) -- report progress ("Engine: Add Engine Component"), publish the new component through its global pointer, append it to the engine's component list and let it announce itself
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ??$AddEngineComponent@VCEnginePrimitiveRenderer@@@CEngine@@QAEXPAVCEnginePrimitiveRenderer@@AAPAV1@E@Z -> ??$AddEngineComponent@VCEnginePrimitiveRenderer@@@CEngine@@AAEXPAVCEnginePrimitiveRenderer@@AAPAV1@E@Z (Ego_r + FableWin)
// Leaf: ??$AddEngineComponent@VCEnginePrimitiveRenderer@@@CEngine@@AAEXPAVCEnginePrimitiveRenderer@@AAPAV1@E@Z
// Link-first (strong-copy rows, 2026-12-22): the growth path is STLport's own vector<CEngineComponent*>::_M_insert_overflow 0x00B292B0 from the shared
//   headers (called out of line), where the row had a stand-in.
//   0x00B59750 takes its PDB name SetGlobalComponentPointer.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2A010, 163 bytes (+ int3 padding). Mangled (PDB family):
//   ??$AddEngineComponent@V<T>@@@CEngine@@AAEXPAV<T>@@AAPAV1@E@Z (private; component, reference to the global pointer, an
//   unsigned char flag this instantiation never reads).
// Label correction: the catalog says AddEngineComponent<CEngineLightingManager>; the single caller (CEngine ctor at
//   0x00B2671E) passes `new` 0x350 bytes built by 0x00B33B50, which stores vtables 0x012A1380 / 0x012A1348 =
//   CEnginePrimitiveRenderer (RTTI), and the global 0x01436E80; so this is the CEnginePrimitiveRenderer instantiation.
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, DisplayProgress 0x009E9F40 (`__fastcall`: text in ecx,
//   the first bool in dl, the float and the second bool on the stack), ~CCharString 0x0099EAE0,
//   CEngineComponent::SetGlobalComponentPointer 0x00B59750 (`GlobalPointerAddress = p`, +4), STLport
//   vector<CEngineComponent*>::_M_insert_overflow 0x00B292B0, CEngineComponent 0x00B59760 (calls its own virtual slot 9 for a
//   CCharString and drops it; named Announce here).
// Layout: the retail CEnginePrimitiveRenderer is 0x350 bytes with its CEngineComponent base (vtable 0x012A1348;
//   PDB CEngineComponent {vptr, void** GlobalPointerAddress +4, bool RenderEnabled +8, uchar KeepAlive +9}) at +0x268;
//   CEngine's EngineComponents vector sits at +0x168 in retail (engine/CEngine.h +0x178: retail STLport vectors are 12 bytes,
//   the PDB's 16), so `this` is a local model.
// Shape: the progress text is a named CCharString in its own block; the push_back argument is the null-checked T* ->
//   CEngineComponent* conversion temporary (homed in the dead `component` slot, `neg ; sbb ; and`), the __true_type tag
//   also addressed there; the member calls go through the unchecked base address kept in edi.
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length);        // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString&, float, bool, bool); }   // 0x009E9F40   // 0x009E9F40
void* FindRef_free_DisplayProgress_1();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it only writes a word through the reference parameter inline, so
// VC7.1 knows the caller's address-taken local does not escape the call.
#pragma auto_inline(off)
__declspec(noinline) void __fastcall NProgressDisplay::DisplayProgress(const CCharString& text, float progress, bool a, bool b)
{
    void* p = FindRef_free_DisplayProgress_1();
    if (!p)
        return;
    *(void**)&text = p;
    
}
#pragma auto_inline(on)


class CEngineComponent { public:                              // vtable 0x012A2544 (as its own object)
    virtual void v00();
    void**        GlobalPointerAddress;                // +0x04
    bool          RenderEnabled;                       // +0x08
    unsigned char KeepAlive;                           // +0x09
    void SetGlobalComponentPointer(void** address);    // 0x00B59750
    void SetupEnableConsoleVariable();                                   // 0x00B59760
};

struct CEnginePrimitiveRendererBody {                  // primary part (vtable 0x012A1380)
    virtual void v00();
    unsigned char _body[0x264];
};
class CEnginePrimitiveRenderer : public CEnginePrimitiveRendererBody, public CEngineComponent { public:   // 0x350 bytes in retail
    unsigned char _tail[0x350 - 0x274];
};

#include "engine/CArray.h"
class CEngine { public:
    unsigned char          _pad000[0x168];
    CArray<CEngineComponent*> EngineComponents;           // +0x168 (retail; PDB +0x178)
private:
    template <class T> void AddEngineComponent(T* component, T*& globalPointer, unsigned char flag);
};

template <class T> void CEngine::AddEngineComponent(T* component, T*& globalPointer, unsigned char flag)
{
    {
        CCharString text("Engine: Add Engine Component", -1);
        NProgressDisplay::DisplayProgress(text, -1.0f, false, false);
    }
    globalPointer = component;
    component->SetGlobalComponentPointer(reinterpret_cast<void**>(&globalPointer));
    EngineComponents.push_back(component);
    component->SetupEnableConsoleVariable();
}

template void CEngine::AddEngineComponent<CEnginePrimitiveRenderer>(CEnginePrimitiveRenderer*, CEnginePrimitiveRenderer*&, unsigned char);