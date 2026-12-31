// Leaf: ?GetSpiritScoreText@CPlayerManager@@QBE_NJAAVCWideString@@@Z
// CPlayerManager::GetSpiritScoreText(long playerNumber, CWideString& text) const -- debug HUD text for a co-op (non-main) player: "P<joystick device + 1>:<spirit score>  "; false for the main player or a player without a hero
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044A2A0, length 256 bytes, `ret 8`.
// Label: 0x00487510 returns CPlayer +0x228 = JoystickDeviceNumber (PDB +0x230 less the 8 bytes of the 4-byte retail
// PlayerModes list); its manifest label "CWorld::DrawGetEnvironment" and the landed "GetPlayerNumber" are wrong.
// Callees: CWideString::operator=(const wchar_t*) 0x0099B800, CPlayerManager::GetPlayer(long) 0x00449910,
// CPlayer::GetPControlledCreature 0x00487DC0, CPlayer::IsMainPlayer 0x00487520, CPlayer::GetJoystickDeviceNumber 0x00487510,
// GFIntToWideString(long) 0x00405F00 and operator+(const wchar_t*, const CWideString&) 0x0099BFF0 (both `__fastcall`,
// hidden result in ecx), CWideString::operator+=(const CWideString&) 0x0099B8D0 / operator+=(const wchar_t*) 0x0099B940,
// ~CWideString 0x0099B510, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const 0x004365B0 (TC 0xc7, the co-op
// spirit), CTCCoopSpirit::GetScore 0x0066FB20 (Ego_r.pdb Score +0x10). Literals L"" 0x0122D70C, L"P" 0x01231CDC,
// L":" 0x0122DE70, L"  " 0x01231CD4.
// Layout: CThing TC mask +0x20 (0xc7 = word 6 bit 7, the sign bit of byte +0x38), Components +0x44.
// Shape: the uninitialised `CTCCoopSpirit* spirit; if (HasTC) spirit = GetTC;` (the stale value is the find key's
// frame word); all wide-string temporaries and the key live in the two dead argument slots.
#include "fable_compiler.h"
typedef unsigned short wchar_t;                        // VC7.1 default: wchar_t is not a native type
class CWideString { public:
    void* PStringData;
    ~CWideString();                                    // 0x0099B510
    const CWideString& operator=(const wchar_t* text); // 0x0099B800
    const CWideString& operator+=(const CWideString& other);   // 0x0099B8D0
    const CWideString& operator+=(const wchar_t* text);        // 0x0099B940
};
CWideString __fastcall GFIntToWideString(long value);                            // 0x00405F00 (hidden result in ecx)
CWideString __fastcall operator+(const wchar_t* left, const CWideString& right);   // 0x0099BFF0 (hidden result in ecx)

class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> CTCEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    CTCEntry* _M_start;
    CTCEntry* _M_finish;
    CTCEntry* _M_end_of_storage;
    const CTCEntry* LowerBound(const ETCInterfaceType& type) const;   // 0x004365B0 (the const instantiation)
    FABLE_FORCEINLINE CTCBase* Find(long type) const
    {
        const CTCEntry* it = LowerBound((ETCInterfaceType)type);
        if (it == _M_finish || type < it->first)
            it = _M_finish;
        return it->second;
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCMap;
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long UsingComponents[8];                  // +0x20
    unsigned char _pad40[4];
    CTCMap        Components;                          // +0x44
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return UsingComponents[type >> 5] & (1UL << (type & 31)); }
    FABLE_FORCEINLINE CTCBase* GetTC(long type) const { return Components.Find(type); }
};
class CThingPlayerCreature : public CThing { };
class CTCCoopSpirit { public:                                 // TC type 0xc7
    long GetScore() const;                             // 0x0066FB20
};

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                            // 0x00487DC0
    bool IsMainPlayer() const;                         // 0x00487520
    long GetJoystickDeviceNumber() const;                      // 0x00487510
};

class CPlayerManager { public: CPlayer const& GetPlayer(long) const; public:
    bool GetSpiritScoreText(long playerNumber, CWideString& text) const;
};

bool CPlayerManager::GetSpiritScoreText(long playerNumber, CWideString& text) const
{
    text = L"";
    CPlayer* player = ((CPlayer*)&this->GetPlayer(playerNumber));
    CThing* hero = player->GetPControlledCreature();
    if (player->IsMainPlayer() || hero == 0)
        return false;
    text += L"P" + GFIntToWideString(player->GetJoystickDeviceNumber() + 1);
    text += L":";
    CTCCoopSpirit* spirit;
    if (hero->HasTC(0xc7))
        spirit = (CTCCoopSpirit*)hero->GetTC(0xc7);
    text += GFIntToWideString(spirit->GetScore());
    text += L"  ";
    return true;
}