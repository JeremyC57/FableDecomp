// CGameScriptThing::SetToKillOnLevelUnload(bool kill) -- when the intelligent pointer at +0xc holds a live thing (not dead: +0x91 bit 0), forward the flag to it (CThing::SetToKillOnLevelUnload @ 0x004C9C40)
// Leaf: ?SetToKillOnLevelUnload@CGameScriptThing@@QAEX_N@Z
// Probe (WN2D, 2026-12-01, wfn2 pool 4): the callee onto engine/CThing.h (FABLE_RETAIL_CTHING: ?SetToKillOnLevelUnload@CThing@@QAEX_N@Z,
//   IsDead), the flag a bool as both PDBs spell CGameScriptThing's (UAEX_N; the row-local model stays non-virtual).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#include "engine/CThing.h"
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointerRow : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
};

class CGameScriptThing { public:
    unsigned char             _pad[0xc];
    CIntelligentPointerRow<CThing> m_thing;            // +0x0c
    void SetToKillOnLevelUnload(bool kill);
};

void CGameScriptThing::SetToKillOnLevelUnload(bool kill)
{
    if (m_thing.GetPItem()) {
        if (!m_thing.GetPItem()->IsDead())
            m_thing.GetPItem()->SetToKillOnLevelUnload(kill);
    }
}
