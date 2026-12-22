// NUISystem::CObserver::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x01246020), the set EventsToObserve at +4 destroyed (0x0052E1E0), then free for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052E2F0, length 39 bytes.
// Leaf: ??_GCObserver@NUISystem@@UAEPAXI@Z
// The chunk label is propagated; the vtable (0x01246020) names the class. Shape: the vtable store, the members, `test byte ptr [esp+8],1`, `ret 4`.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC
namespace NUISystem { enum EEvent; }
template <> std::set<NUISystem::EEvent>::~set();       // 0x0052E1E0
namespace NUISystem {
class CObserver { public:                          // vtable 0x01246020, RTTI .?AVCObserver@NUISystem@@ (no bases)
    std::set<EEvent> EventsToObserve;              // +0x04 (Ego_r.pdb)
    bool PreventObservation;                       // +0x10
    CObserver() : PreventObservation(false) { }    // 0x0052D9E0
    FABLE_FORCEINLINE virtual ~CObserver() { }     // slot 0
    virtual void ProcessEvent(EEvent event) = 0;   // slot 1 (retail: _purecall)
    virtual bool IsObservingEvent(EEvent event);   // slot 2, 0x0052D900
    virtual void ObserveEvent(EEvent event);       // slot 3, 0x0052DA20
    virtual void IgnoreEvent(EEvent event);        // slot 4, 0x0052D940
    virtual void IgnoreAllEvents();                // slot 5, 0x0052D9A0
    virtual void ObserveAllEvents();               // slot 6, 0x0052D7B0
    virtual void SetPreventObserving(bool prevent);   // slot 7, 0x0041C580
};

}
void Construct_0052e2f0(NUISystem::CObserver* object)   // Fidelity: scaffolding, not retail: uses the inline constructor, so that the object emits the class table and with it the deleting destructor
{
    object->NUISystem::CObserver::CObserver();
}
