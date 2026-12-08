// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?_M_increment@_Rb_global@@SAPAUSRbNode@@PAU2@@Z.
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL        // DEF56: the shared bitset<274>, test() declared only (0x00410DE0), replaces the row-local stand-in
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "fable_compiler.h"
#pragma optimize("s", on)
#include "stlport/fable_map.h"
// CTCVillage::IsHeroMurderer() -- true when the hero's deed log holds, for any of the village's recorded crime handles, a murder deed (type 9) with its flag at +0x23 set
// Leaf: IsHeroMurderer
// Naming wave 18: the interface-presence stand-in CBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe @ 0x0065A1FD, 146 bytes; size TU (unaligned entry, `push 51h ; pop edi`): `optimize("s",on)`.
// Callees: CWorld::PeekMyPlayer() 0x0049D9D0 (on CMainGameComponent::Get() 0x013B86A0 +0x24); CPlayer::GetPControlledCreature()
//          0x00487DC0; std::bitset<>::test(size_t) const 0x00410DE0 (interface 81); CVectorMap<ETCInterfaceType,CTCBase*>::
//          LowerBound 0x0040F020 (inlined GetTC); CTCHeroOpinionDeedLog::GetDeedFromHandle(long) 0x006C58F0; STLport
//          _Rb_global<bool>::_M_increment 0x004292C0 (__cdecl, manifest "CMemoryAllocatorVariableSize::GetNoAllocatedAreas"
//          is propagated).
// Layout: retail CTCVillage PlayersCrimes (set<long>, 12 bytes: header node pointer first) +0x64 (PDB +0xdc); set node value
//         at +0x10; COpinionDeed: type +0x00, flag byte +0x23.
// Shape: GetTC goes through an inline map member find(&key, key) that returns `last` on a miss (`cmp [eax],edi ; jg`, the
//        result in the map's esi; the open-coded select puts it in ecx, a `const long&` key is re-read); the GetTC key is a frame local ([ebp-4]); `this` spilled to [ebp-8]; the set walk keeps end() in edi and steps with
//        the static increment; the found arm's `mov al,1` jumps back to the shared epilogue.
class CTCBase;
class CThing;

// agentNF16: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
    FABLE_FORCEINLINE value_type* find(const ETCInterfaceType& key, long value)
    {
        value_type* it = LowerBound(key);
        if (it == _M_finish || value < it->first)
            return _M_finish;
        return it;
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    std::bitset<274>       m_present;                    // +0x20 (the shared STLport bitset: 9 words, to +0x44)
    CInterfaceMap m_interfaces;                 // +0x44
    bool HasTC(long type) const { return m_present.test(type); }
    FABLE_FORCEINLINE CTCBase* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)interfaceType;
        return m_interfaces.find(type, interfaceType)->second;
    }
};
class CThingPlayerCreature : public CThing { };

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                // 0x00487DC0
};
class CWorld {
public:
    CPlayer const* PeekMyPlayer() const;   // 0x0049D9D0 (Ego_r.pdb ?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ)
private:           // 0x0049D9D0
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad[0x24];
    CWorld*       World;                        // +0x24
};

class COpinionDeed { public:
    long          Type;                         // +0x00 (9 = murder)
    unsigned char _pad_0x04[0x1f];
    bool          Flag23;                       // +0x23
};
class CTCHeroOpinionDeedLog { public: COpinionDeed const* GetDeedFromHandle(long a0) const; private:   // 0x006C58F0
};

struct SRbNode {                                // STLport _Rb_tree_node<long>
    long     _M_color;
    SRbNode* _M_parent;
    SRbNode* _M_left;
    SRbNode* _M_right;
    long     _M_value_field;                    // +0x10
};

class CTCVillage { public:
    unsigned char _pad_0x00[0x64];
    SRbNode*      PlayersCrimes;                // +0x64 set<long> header node
    bool IsHeroMurderer();
};

bool CTCVillage::IsHeroMurderer()
{
    CThing* hero = ((CPlayer*)((CWorld*)(CMainGameComponent::Get()->World))->PeekMyPlayer())->GetPControlledCreature();
    if (hero && hero->HasTC(81)) {
        CTCHeroOpinionDeedLog* log = (CTCHeroOpinionDeedLog*)hero->GetTC(81);
        SRbNode* end = PlayersCrimes;
        for (SRbNode* it = end->_M_left; it != end; it = (SRbNode*)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)it)) {
            COpinionDeed* deed = ((COpinionDeed*)log->GetDeedFromHandle(it->_M_value_field));
            if (deed && deed->Type == 9 && deed->Flag23)
                return true;
        }
    }
    return false;
}