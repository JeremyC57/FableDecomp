// Leaf: ?SetToKillOnLevelUnload@CGameScriptThing@@UAEX_N@Z
// CGameScriptThing::SetToKillOnLevelUnload(bool kill) -- when the intelligent pointer at +0xc holds a live thing (not dead: +0x91 bit 0), forward the flag to it (CThing::SetToKillOnLevelUnload @ 0x004C9C40)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D03A0, length 64 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 three times (on +0xc; the pointer re-fetched for every access), CThing::SetToKillOnLevelUnload @ 0x004C9C40 (on the thing, the flag).
// Shape: the intelligent pointer's address kept in esi, `ret 4`.
// Name fix (PLAN3 S2_LV1): was the non-virtual stand-in ?SetToKillOnLevelUnload@CGameScriptThing@@QAEXJ@Z on a vptr-less pad; now the
//   RTTI-placed virtual ?SetToKillOnLevelUnload@CGameScriptThing@@UAEX_N@Z (Ego_r + FableWin); the model's vptr takes 4 of the leading
//   pad bytes, so m_thing stays at +0x0c. The flag goes through as `bool`, as CThing::SetToKillOnLevelUnload(bool) takes it (Ego_r +
//   FableWin ?SetToKillOnLevelUnload@CThing@@QAEX_N@Z, the 0x004C9C40 self); the callee's class is still the local CThing_Retail
//   (T3 nf291: the CThing port), so its binding letters move to `QAEX_N` and only the class token stays wrong. Bytes unchanged.
struct CTCGraphicAppearance_Retail;
class CCharString { public:
    void* m_pData;
    CCharString(const CCharString& other);         // 0x0099EC30
    CCharString(const char* text, long length);    // 0x0099EBF0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};
class CThing_Retail { public:
    unsigned char  _pad00[0x10];
    unsigned char  m_type;                         // +0x10 (1 = the player creature)
    unsigned char  _pad11[0x53];
    CTCGraphicAppearance_Retail* m_pAppearance;    // +0x64
    unsigned char  _pad68[4];
    unsigned char  m_flags;                        // +0x6c
    unsigned char  _pad6d[0xb];
    CCharString    m_dataString;                   // +0x78
    unsigned char  _pad7c[0x15];
    unsigned char  m_dead : 1;                     // +0x91 bit 0
    unsigned char  m_91_1 : 7;
    void SetToKillOnLevelUnload(bool kill);        // 0x004C9C40
    long GetCurrentStateGroupType();               // 0x006D5AE0 (the label "_Cons_val<...>" is propagated)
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

class CGameScriptThing { public:
    virtual void v00();                                     // +0x00 vptr
    unsigned char             _pad[0xc - 4];
    CIntelligentPointer<CThing_Retail> m_thing;            // +0x0c
    virtual void SetToKillOnLevelUnload(bool kill);
};

void CGameScriptThing::SetToKillOnLevelUnload(bool kill)
{
    if (m_thing.GetPItem()) {
        if (!m_thing.GetPItem()->m_dead)
            m_thing.GetPItem()->SetToKillOnLevelUnload(kill);
    }
}