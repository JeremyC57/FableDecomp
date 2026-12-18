// CAtmosProcess::CMyAtmosMap::GetBlockValue(const C2DCoordI&) -- virtual slot 0: when the game object exists and
// Leaf: ?GetBlockValue@CMyAtmosMap@@UAEJABVC2DCoordI@@@Z
// Naming wave 18: the global stand-in g_pGame (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// the world's map is not in its disabled state, forwards the block coordinate to the map's lookup; otherwise 0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B1580, length 50 bytes.
// Callees: CWorld::GetMap (vtable slot 12, +0x30) on the world at +0x24 of the global game object @ 0x013B86A0,
//          CWorldMap::GetSoundThemeAtBlock 0x0063A6E0 (tail-called: same argument, same `ret 4`; Ego_r.pdb / FableWin.pdb
//          ?GetSoundThemeAtBlock@CWorldMap@@QBEKABVC2DCoordI@@@Z, P4A round 24: was the stand-in ?GetBlockValue@CWorldMap@@QAEJABVC2DCoordI@@@Z).
// The map is fetched twice through the virtual call (not CSE'd) and the second one is a named local so the
// virtual call is evaluated before the argument is loaded (an inline expression pushes the argument first); the
// long result (`xor eax,eax`) and the pass-through argument make the forwarding a sibling-call `jmp`. The byte
// at +0x4c of the map is a disabled flag.
class C2DCoordI;

class CWorldMap { public:
    unsigned char _pad[0x4c];
    bool m_disabled;                                     // +0x4c
    unsigned long GetSoundThemeAtBlock(const C2DCoordI& pos) const;   // 0x0063A6E0
};

class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual CWorldMap* GetMap();                         // slot 12 (+0x30)
};

class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad[0x24];
    CWorld* m_pWorld;                                    // +0x24
};

struct CMyAtmosMap {
    virtual long GetBlockValue(const C2DCoordI& block);
    virtual float GetBlockHeight(const C2DCoordI& block);
};

long CMyAtmosMap::GetBlockValue(const C2DCoordI& block)
{
    if (CMainGameComponent::Get()) {
        if (!CMainGameComponent::Get()->m_pWorld->GetMap()->m_disabled) {
            CWorldMap* map = CMainGameComponent::Get()->m_pWorld->GetMap();
            return map->GetSoundThemeAtBlock(block);
        }
    }
    return 0;
}