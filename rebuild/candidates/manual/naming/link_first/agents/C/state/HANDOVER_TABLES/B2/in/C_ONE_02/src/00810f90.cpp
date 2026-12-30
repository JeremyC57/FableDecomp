// CIsHitEventHasHitByThing::operator()(const SHitEvent* event) -- true when the event's record (+8) still points at a live thing (the intelligent pointer at +0x50, GetPItem @ 0x00A01B50; +0x91 bit 0 clear)
// Leaf: ??RCIsHitEventHasHitByThing@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z
// Naming (R1, 2026-12-24): the self was ??RCIsHitEventHasHitByThing@@QAE_NPBUSHitEvent_00810f90@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00810F90, length 48 bytes.
// Shape: `this` unused, `test byte ptr [eax+91h],1`, `mov al,1` / `xor al,al`, `ret 4`.
class CThing_Retail { public:
    unsigned char _pad[0x91];
    unsigned char m_91_0 : 1;                      // +0x91 bit 0
    unsigned char m_91_1 : 7;
};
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
struct SHitRecord_00810f90 {
    unsigned char              _pad[0x50];
    CIntelligentPointer<CThing_Retail> m_hitBy;            // +0x50
    CThing_Retail* GetHitBy() const { return m_hitBy.GetPItem(); }   // `lea ecx,[eax+50h]`: an inline accessor on the record
};
namespace NEntityEvents {
class CEventHitBase { public:
    unsigned char        _pad[8];
    SHitRecord_00810f90* m_pRecord;                // +0x08
};
class CIsHitEventHasHitByThing { public:
    bool operator()(const CEventHitBase* event) const;
};

bool CIsHitEventHasHitByThing::operator()(const CEventHitBase* event) const
{
    CThing_Retail* thing = event->m_pRecord->GetHitBy();
    if (thing && !thing->m_91_0)
        return true;
    return false;
}
}