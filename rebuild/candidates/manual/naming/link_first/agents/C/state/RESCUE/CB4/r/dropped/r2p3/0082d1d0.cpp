// CThingBuilding::GetHighlightInfo_slot34(SThingHighlightInfo* info) -- fills the highlight record: the owning player's def colour when the player is local, else opaque black; alpha from the building's normalised time clamped to 0..1; scale 1; flagged valid; reports false
// Leaf: ?GetHighlightInfo_slot34@CThingBuilding@@QAE_NPAUSThingHighlightInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082D1D0, 187 bytes (+5 int3). `ret 4`, bool in al. CThingBuilding vtable 0x0124509C slot 34 (+0x88).
//         Catalog name CThingBuilding::vfunc_34; the creature twin is 0x00830CB0 (which also tests PlayerNumber and uses 0.7).
// Callees: CThing::GetPlayerManager() 0x004C79F0 (manifest "CViewBase::GetDisplayEngine" propagated), CPlayerManager::GetPlayer(long)
//          0x00449910, the player's bool query 0x0099A330 (manifest "CTCInventoryBase::GetCanItemBeQuickAssigned" propagated; IsLocal
//          here), CDefClassBase virtual slot 1 (Delete), the building's normalised time 0x006A4E40 (manifest "CParticleSystem::
//          GetNormalisedTime" propagated). Floats: 0.0f @ 0x0122DEDC, 1.0f @ 0x0122DED8.
// Shape: the local colour is the def's four-byte colour copied whole (kept in esi) or the frame record of opaque black; the
//        1.0f constant is shared by the scale store and the clamp (edx); the def copy adds a reference under a null test and
//        releases through a register decrement without one.
// Layout: CThing PlayerNumber +0x90; CPlayer::PlayerDef +0x21C; CPlayerDef::Colour +0x40 (def classes pack to 1).

class CRGBColour { public:                                  // retail byte order B, G, R, A (landed twin 0x006A9D10)
    unsigned char B, G, R, A;
    CRGBColour() { }
    CRGBColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
};
class CDefPointeeBase { public:
    virtual void v00();
    virtual void Delete();                           // slot 1 (+0x04)
    long RefCount;                                   // +0x04
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) Delete(); }
};
template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) Object->AddRef(); }
    ~CDefPointer() { if (Object) Object->Release(); }
    T* operator->() const { return Object; }
};
class CPlayerDef : public CDefPointeeBase { public:
    unsigned char _pad08[0x40 - 0x08];
    CRGBColour    Colour;                            // +0x40
};
class CInitBaseClass { public:
    bool IsValid() const;   // 0x0099A330 (Ego_r.pdb ?IsValid@CInitBaseClass@@QBE_NXZ)
};
class CPlayer { public:
    unsigned char          _pad00[0x21c];
    CDefPointer<CPlayerDef> PlayerDef;               // +0x21c
};
class CPlayerManager { public:
    const CPlayer& GetPlayer(long number) const;           // 0x00449910
};
struct SThingHighlightInfo {                         // descriptive
    long       _unused;
    float      Scale;                                // +0x04
    float      Alpha;                                // +0x08
    CRGBColour Colour;                               // +0x0c
    bool       Valid;                                // +0x10
};
class CThingPhysical { public: float GetHealthPercentage() const; };   // 0x006A4E40 (Ego_r.pdb CThingPhysical, const)
class CThingBuilding : public CThingPhysical { public:   // (the building is a CThingPhysical: the health fraction is its base accessor)
    unsigned char _pad00[0x90];
    signed char   PlayerNumber;                      // +0x90
    bool GetHighlightInfo_slot34(SThingHighlightInfo* info);
};
// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3; q1: the PDB member keeps its protected / private access and a friend line gives the caller access):
//   0x004C79F0 ?PeekPlayerManager@CThing@@IBEABVCPlayerManager@@XZ (was ?GetPlayerManager@CThingBuilding@@QAEPAVCPlayerManager@@XZ)
class CThingBuilding;
class CThing { protected: CPlayerManager const& PeekPlayerManager() const; friend class CThingBuilding; };
bool CThingBuilding::GetHighlightInfo_slot34(SThingHighlightInfo* info)
{
    CRGBColour colour;
    CPlayer* player = const_cast<CPlayer*>(&const_cast<CPlayerManager*>(reinterpret_cast<const CPlayerManager*>(&reinterpret_cast<const CThing*>(this)->PeekPlayerManager()))->GetPlayer(PlayerNumber));
    if (((CInitBaseClass*)player)->IsValid() == true) {
        CDefPointer<CPlayerDef> def(player->PlayerDef);
        colour = def->Colour;
    } else {
        colour = CRGBColour(0, 0, 0, 255);
    }
    float time = GetHealthPercentage();
    info->Alpha = time;
    if (time < 0.0f)
        info->Alpha = 0.0f;
    else if (time > 1.0f)
        info->Alpha = 1.0f;
    info->Colour = colour;
    info->Valid = true;
    info->Scale = 1.0f;
    return false;
}
