// NAnimationEvents::CManager::GetEmbeddedEventsBetweenTimes(long, CSmallVector<CEvent,32>&, float, float) -- for every timing event embedded in the animation's stats, append a CEvent (symbol index, externally-imported flag, normalised time) when its time / Duration lies in [start, end]; true when any was added
// Leaf: ?GetEmbeddedEventsBetweenTimes@CManager@NAnimationEvents@@ABE_NKAAV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@MM@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9820, 311 bytes (`ret 0x10`).
// Callees: the bank (+4) GetAnimationInfo 0x00A242C0 (labelled CTCInventoryAbilities::GetAbilityLevel), C3DAnimationInfo::
//   GetAnimationStats 0x00A269C0 (CCountedPointer by hidden pointer), the stats' timing-event name list 0x00A4EF90 (labelled
//   CGraphicDataBank::ChangeScene) and per-name time 0x00A4EAE0 (labelled CRegion::SetMiniMapRegionExitTextOffsetY), the symbol
//   map (+8) Lookup 0x009E5120, CSmallVector<CEvent,32>::resize 0x006FADE0, ~CCharString 0x0099EAE0, free 0x00BFEA14,
//   operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb CEvent (Index:30, ExternallyImported:1, StopEvent:1, Time), CSmallVector {Start, Size}, C3DAnimationStats
//   Duration +0x0c.
// Shape: Duration through an inline getter (its value is fetched before the time call and parked in the dead `events` argument
//   slot: right operand of `/` first); the new event is a NAMED local whose bitfields are all assigned (one and/or word in esi,
//   the time spilled once on the true path, the x87 value kept on the stack through both fcom tests); the name vector's
//   destructor is STLport's `_Destroy(first, last)` + free.
extern "C" void __cdecl free(void* p);             // 0x00BFEA14
void operator delete(void* p);                     // 0x00BFE9BC
class CCharString { public:
    void* PStringData;
    ~CCharString();                                // 0x0099EAE0
};
#include "engine/CCountedPointer.h"
namespace std {
template <class T> inline void _Destroy(T* first, T* last)
{
    for (; first != last; ++first)
        first->~T();
}
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:                 // STLport vector, 12 bytes
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    ~vector()
    {
        _Destroy(_M_start, _M_finish);
        if (_M_start)
            free(_M_start);
    }
};
}
class C3DAnimationStats { public:
    unsigned char _pad00[0x0c];
    float         Duration;                        // +0x0c
    float GetDuration() const { return Duration; }
    void GetAllEventNames(std::vector<CCharString>& names) const;   // 0x00A4EF90
public:
    float GetEventTime(const CCharString&) const;   // 0x00A4EAE0
};
class C3DAnimationInfo { public:
public:
    CCountedPointer<C3DAnimationStats const> GetAnimationStats() const;   // 0x00A269C0
};
class CMeshDataBank { public:
public:
    const C3DAnimationInfo* PeekAnimation(unsigned long) const;   // 0x00A242C0
};
class CSymbolMap { public:
public:
    long GetSymbolSLONG(const CCharString&) const;   // 0x009E5120
};
template <class T, int N> class CSmallVector { public:
    T*   Start;                                    // +0x00
    long Size;                                     // +0x04
    void resize(long size, const T& fill);         // 0x006FADE0
};
namespace NAnimationEvents {
class CEvent { public:                                    // 8 bytes
    unsigned long Index : 30;
    unsigned long ExternallyImported : 1;
    unsigned long StopEvent : 1;
    float         Time;
    CEvent() { }
};
class CManager { public:
    void*           __vftable;                     // +0x00
    CMeshDataBank* Bank;                          // +0x04
    CSymbolMap      Symbols;                       // +0x08
private:
    bool GetEmbeddedEventsBetweenTimes(unsigned long animation, CSmallVector<CEvent, 32>& events, float start, float end) const;
};

bool CManager::GetEmbeddedEventsBetweenTimes(unsigned long animation, CSmallVector<CEvent, 32>& events, float start, float end) const
{
    CCountedPointer<const C3DAnimationStats> stats = Bank->PeekAnimation(animation)->GetAnimationStats();
    std::vector<CCharString> names;
    stats->GetAllEventNames(names);
    bool found = false;
    for (CCharString* name = names._M_start; name != names._M_finish; ++name) {
        unsigned long index = Symbols.GetSymbolSLONG(*name);
        float time = stats->GetEventTime(*name) / stats->GetDuration();
        if (time >= start && time <= end) {
            CEvent event;
            event.Index = index;
            event.ExternallyImported = 1;
            event.StopEvent = 0;
            event.Time = time;
            found = true;
            events.resize(events.Size + 1, CEvent());
            events.Start[events.Size - 1] = event;
        }
    }
    return found;
}
}