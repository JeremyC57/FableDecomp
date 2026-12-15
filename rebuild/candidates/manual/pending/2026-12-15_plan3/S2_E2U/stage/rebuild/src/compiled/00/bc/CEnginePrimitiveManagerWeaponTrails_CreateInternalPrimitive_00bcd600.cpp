// CEnginePrimitiveManagerWeaponTrails::CreateInternalPrimitive(long type) -- only for type 0x13: allocate and construct a weapontrail primitive (0x7c bytes: base type 0x13, flags 0x200000, the words at +0x5c..+0x70 cleared); null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCD600.
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @ 0x00B8FF00 (0x13, 0x200000). Vtable 0x012A6B24 =
// CEngineInternalPrimitiveWeaponTrail (rtti-vtables.tsv). Shape: the type test `cmp [esp+4],0x13 ; je` precedes `push esi` (an early `xor eax,eax ; ret 4`); the zero register edi clears the words after the base constructor; `this` is unused.
// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerWeaponTrails@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManagerWeaponTrails); the local model
//   declares it public virtual, taking EEnginePrimitiveType (MS forward enum, as engine/CEnginePrimitive.h); the model has no data members, so nothing moves.
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

class CEngineInternalPrimitiveBase { public:              // engine/CEngineInternalPrimitiveBase.h (PDB, 0x48 bytes): the base constructor takes (type, flags)
    virtual void v00();
    unsigned char _pad04[0x44];                    // +0x04 .. +0x48
    CEngineInternalPrimitiveBase(long type, unsigned long flags);   // 0x00B8FF00
};

struct SZeroWords_5c {                           // 6 words cleared by its own inline constructor (after the vtable store)
    long m_0;
    long m_1;
    long m_2;
    long m_3;
    long m_4;
    long m_5;
    SZeroWords_5c() : m_0(0), m_1(0), m_2(0), m_3(0), m_4(0), m_5(0) { }
};

class CEngineInternalPrimitiveWeaponTrail : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A6B24; 0x7c bytes
    unsigned char _pad48[0x14];            // +0x48 .. +0x5c (not initialised here)
    SZeroWords_5c m_words5c;               // +0x5c .. +0x74
    unsigned char _rest74[0x8];            // +0x74 .. +0x7c (not initialised here)
    virtual void v00();
    CEngineInternalPrimitiveWeaponTrail() : CEngineInternalPrimitiveBase(0x13, 0x200000), m_words5c() { }
};

enum EEnginePrimitiveType;                         // MS forward enum (int-sized)
class CEnginePrimitiveManagerWeaponTrails { public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
};

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerWeaponTrails::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type != 0x13)
        return 0;
    return new CEngineInternalPrimitiveWeaponTrail;
}