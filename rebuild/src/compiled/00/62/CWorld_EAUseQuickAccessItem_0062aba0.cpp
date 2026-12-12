// CWorld::EAUseQuickAccessItem(const CGameEvent*) -- game-event action: unless the player is in mode 0x2F or its controlled creature's interface 0xA7 blocks it, read the slot from the event and have the hero's inventory use it (-2 = the guild seal, context-sensitive slots first, then quick-access slots)
// Leaf: EAUseQuickAccessItem
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062ABA0, 491 bytes (+ int3 padding), `ret 4`, /GS (cookie 0x0139C8A8).
//   PDB ?EAUseQuickAccessItem@CWorld@@QAEXPBVCGameEvent@@@Z.
// Callees: CWorld::GetPlayer(long) 0x0049D850 (x2), CPlayer::HasMode 0x00634160, CPlayer::PeekPControlledCreature
//   0x00487DD0 (x2), CPlayer::GetPControlledCreature 0x00487DC0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x004365B0
//   (interface 0xA7) and 0x0040F020 (interface 0x11 = CTCInventory) -- distinct retail copies, CGameEvent::GetData
//   0x009F17A0, CMemoryBuffer::Read 0x009F18F0, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0
//   ("OBJECT_GUILD_SEAL_1" 0x01251B4C), CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410,
//   CGamePlayerInterface::GetNumberOfContextSensitiveItemButtons 0x00445960 (x2), CTCInventory::OnItemSelected (vtable slot 33,
//   +0x84), UseContextSensitiveItem 0x00583A92, UseQuickAccessItem 0x005840A6, the current action's slot 39 (+0x9C),
//   __security_check_cookie 0x00BFE9F9.
// Layout: local models at retail offsets, as the landed siblings EAUseQuickAccessItemInCutscene 0x0062AD90 and
//   EAChargeQuickAccessItem 0x00629B10 (engine/ headers carry the PDB's 16-byte containers): CThing interface bitset
//   +0x20, interface map +0x44, Dead +0x91 bit 0, CThingCreatureBase PCurrentAction +0x100 (PDB +0x11C); CPlayer
//   PlayerInterface +0xC; CWorld DefinitionManager +0x10.
// NF95 2026-11-19 (q11320): the unpacking buffer is Ego_r.pdb CGameEventDataPackage (engine/CGameEventDataPackage.h layout, 0x2C bytes)
//   read through ?GetData@CGameEventDataPackage@@QAEXJPAX@Z 0x009F18F0 (Ego_r.pdb 0x00B454F0 / FableWin.pdb 0x030A2200) and filled by
//   ?GetDataPackage@CGameEvent@@QBEXPAVCGameEventDataPackage@@@Z 0x009F17A0 (Ego_r.pdb 0x00B453F0); were the stand-ins
//   CMemoryBuffer::Read(unsigned long, void*) and CGameEvent::GetData(CMemoryBuffer&).
// NF97 2026-11-19 (port): the read buffer is the shared engine/CGameEventDataPackage.h class (FABLE_RETAIL_CGAMEEVENTDATAPACKAGE:
//   inline ctor zeroing Length / StartPos / EndPos, GetData 0x009F18F0), no longer a local model.
//   The local made-up reader helper is replaced by the FableWin.pdb typed reader (opt-in FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_TYPED_READERS:
//   GetUBYTE / GetUWORD / GetFloat / GetSLONG, expanded in place); a direct GetData read into the local differs.
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_TYPED_READERS
#include "fable_compiler.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
#include "engine/CGameEventDataPackage.h"
class CGameEvent { public:
    long          Type;                            // +0x00
    signed char   Player;                          // +0x04
    unsigned char Data[32];                        // +0x05
    unsigned char EndPos;                          // +0x25
    bool          Valid;                           // +0x26
    bool          Replacement;                     // +0x27
    void GetDataPackage(CGameEventDataPackage* package) const;     // 0x009F17A0
};

class CTCBase;
// agentNF15: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    const value_type* LowerBound(const ETCInterfaceType& key) const;   // 0x004365B0
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#pragma auto_inline(off)
// inline + noinline: this TU's copy is pick-any (COMDAT selection 2), as the owners 0x0040F020 / 0x004365B0 and every other landed copy emit it (was a strong selection-1 copy).
inline __declspec(noinline) CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    value_type* it = _M_start;
    long count = _M_finish - _M_start;
    while (count > 0) {
        long half = count / 2;
        if (it[half].first < key) {
            it += half + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return it;
}
#pragma auto_inline(on)

class CCreatureActionBase { public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38();
    virtual bool BlocksQuickAccess();              // slot 39 (+0x9C)
};

struct CTCInterfaceA7 {                            // interface 0xA7: a flag at +0xC vetoes item use
    unsigned char _pad[0xc];
    bool Blocking;                                 // +0xC
};

class CTCInventory { public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32();
    virtual void OnItemSelected(long defIndex, bool* handled);   // slot 33 (+0x84)
    void UseContextSensitiveItem(long slot);       // 0x00583A92
    void UseQuickAccessItem(long slot);            // 0x005840A6
};

class CThingCreatureBase { public:
    void* m_pVtable;
    unsigned char _pad04[0x20 - 4];
    unsigned long UsingComponents[9];              // +0x20 bitset<274>
    CInterfaceMap Components;                      // +0x44
    unsigned char _pad4c[0x91 - 0x4c];
    unsigned char Dead : 1;                        // +0x91 bit 0
    bool HasTC(long type) const
    {
        if (UsingComponents[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)interfaceType;
        CInterfaceMap* map = &Components;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->_M_finish || interfaceType < it->first)
            it = map->_M_finish;
        return (T*)it->second;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC2(long interfaceType) const
    {
        ETCInterfaceType type = (ETCInterfaceType)interfaceType;
        const CInterfaceMap* map = &Components;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->_M_finish || interfaceType < it->first)
            it = map->_M_finish;
        return (T*)it->second;
    }
    unsigned char _pad92[0x100 - 0x92];
    CCreatureActionBase* PCurrentAction;           // +0x100 CCountedPointer<CCreatureActionBase>::Data
};
class CThingPlayerCreature : public CThingCreatureBase { };

class CGamePlayerInterface { public:
    long GetNumberOfContextSensitiveItemButtons() const;   // 0x00445960 (NF95 q11465: Ego_r.pdb 0x004431A0 + FableWin.pdb 0x01A9BAB0)
};
enum EPlayerMode { PLAYER_MODE_0x2F = 0x2f };
class CPlayer { public:
    unsigned char _pad00[0xc];
    CGamePlayerInterface* PlayerInterface;         // +0xC
    bool HasMode(EPlayerMode mode) const;                // 0x00634160
    CThingPlayerCreature* GetPControlledCreature() const;         // 0x00487DC0
    const CThingPlayerCreature* PeekPControlledCreature() const;   // 0x00487DD0
};
class CDefinitionManager { public:
public:
    long GetDefGlobalIndexFromName(const CCharString&) const;   // 0x009AD410
};
class CWorld { public:
    unsigned char _pad00[0x10];
    CDefinitionManager* DefinitionManager;         // +0x10
protected:
    CPlayer* GetPlayer(unsigned long number);               // 0x0049D850 ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z (Ego_r/FableWin, protected)
public:
    void EAUseQuickAccessItem(const CGameEvent* event);
};

void CWorld::EAUseQuickAccessItem(const CGameEvent* event)
{
    CPlayer* eventPlayer = GetPlayer(event->Player);
    if (eventPlayer->HasMode(PLAYER_MODE_0x2F))
        return;
    CPlayer* controller = GetPlayer(event->Player);
    const CThingCreatureBase* controlled = controller->PeekPControlledCreature();
    if (controlled && !controlled->Dead) {
        const CThingCreatureBase* creature = controller->PeekPControlledCreature();
        if (creature->HasTC(0xA7) && creature->GetTC2<CTCInterfaceA7>(0xA7)->Blocking)
            return;
    }
    long number = event->Player;
    CPlayer* player = GetPlayer(number);
    CThingCreatureBase* hero = player->GetPControlledCreature();
    if (!hero || hero->Dead)
        return;
    if (hero->PCurrentAction && hero->PCurrentAction->BlocksQuickAccess())
        return;
    CGameEventDataPackage buffer;
    event->GetDataPackage(&buffer);
    if (!hero->HasTC(0x11))
        return;
    CTCInventory* inventory = hero->GetTC<CTCInventory>(0x11);
    if (!inventory)
        return;
    long slot = buffer.GetSLONG();
    if (slot == -2) {
        long defIndex = DefinitionManager->GetDefGlobalIndexFromName("OBJECT_GUILD_SEAL_1");
        bool handled;
        inventory->OnItemSelected(defIndex, &handled);
        return;
    }
    if (slot > -1) {
        if (slot < player->PlayerInterface->GetNumberOfContextSensitiveItemButtons())
            inventory->UseContextSensitiveItem(slot);
        else
            inventory->UseQuickAccessItem(slot - player->PlayerInterface->GetNumberOfContextSensitiveItemButtons());
    }
}