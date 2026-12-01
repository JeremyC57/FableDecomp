// CThingFilter_IsValidAttackTargetForCreature::operator()(CThing* thing) const -- a valid attack target is perceived (when awareness is checked), an enemy, attackable by a willing creature, not excluded, not on the ignore list, engageable, and a ghost exactly when the attacker is the ghost-exclaiming kind
// Leaf: ??RCThingFilter_IsValidAttackTargetForCreature@@QBE_NPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F6DF0, length 237 bytes, `ret 4`, bool in al.
// Callees: the aware-of test @ 0x00864600 (`__fastcall` creature, thing, false; `ret 4`; the manifest label is propagated,
//   neighbour of CanCreatureSeeCreature 0x008645E0), the member filters' operator()(CThing*): CThingFilter_EnemyCreature
//   @ 0x006A7550, CThingFilter_IsAICreatureWillingToAttack @ 0x006A7570, CThingFilter_IsNot @ 0x006A76A0,
//   CThingFilter_IsNotList @ 0x006A7EB0, CThingFilter_IsThingAbleToBeEngagedInCombat @ 0x006A7580 (the three 0x006A75xx
//   manifest labels are propagated _Cons_val names), CDefClassBase::GetSubDef<CCreatureDef> @ 0x00485815, the defs'
//   virtual Destroy (slot 1).
// Layout: CThingFilter_IsValidAttackTargetForCreature (Ego_r.pdb, 32 bytes, matches retail): FilterWilling +0, FilterAware
//   +4, FilterNot +8, FilterAbleToBeEngaged +0xc, FilterEnemy +0x10, FilterNotInList +0x14, CheckAwareness +0x1c,
//   IAmAGhostExclaim +0x1d; retail CThing PBaseDef +0x70; retail CCreatureDef AGhostIsWhatIBe +0xe4 (PDB +0xf8).
// Shape: the awareness filter is inline (its creature loaded into ecx); the sub-def is read through the by-value base-def
//   temporary of the landed CTCAnimationComplex::OnCreate (add-ref, GetSubDef, release in one expression) into a
//   CDefPointer out pointer homed in the dead argument slot, copied to a local and released by hand on each exit
//   (null-tested only on the success exit); the ghost rule is two separate mismatch tests. GetSubDef has a same-TU
//   out-slot-only stand-in body; the six filter tests are one `||` condition, so every early exit shares the first
//   ghost exit's `pop edi ; xor al,al ; pop esi ; ret 4` tail.
class CThing;
class CThingAICreature;
bool __fastcall IsAICreatureAwareOfMoreGenerous_00864600(CThingAICreature* creature, CThing* thing, bool flag);   // 0x00864600

class CDefPointeeBase { public:
    virtual void Destroy0();
    virtual void Destroy();                     // slot 1 (+0x04)
    long RefCount;                              // +0x04
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) Destroy(); }
};
// agentNF15: the pointee is held non-const whatever T is (engine/CDefPointer.h stores CDefPointeeBase*), so the
//   CDefPointer<const T> out slots of the const def lookups keep the landed member code.
template <class T> struct CDefNonConst { typedef T Type; };
template <class T> struct CDefNonConst<const T> { typedef T Type; };
template <class T> class CDefPointer { public:
    typename CDefNonConst<T>::Type* Object;
    CDefPointer() : Object(0) { }
};
template <class T> struct CCountedDefPointer {  // the by-value CDefPointer<T> copy: add-ref on copy, release on destruction
    T* Object;
    CCountedDefPointer(T* object) : Object(object) { if (Object) Object->AddRef(); }
    ~CCountedDefPointer() { if (Object) Object->Release(); }
    T* operator->() const { return Object; }
};
class CCreatureDef : public CDefPointeeBase { public:
    unsigned char _pad08[0xe4 - 0x08];
    bool AGhostIsWhatIBe;                       // +0xe4
};
class CDefClassBase : public CDefPointeeBase { public:
    template <class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x00485815 GetSubDef<CCreatureDef> (Ego_r.pdb member template)
};
void* Find_CDefClassBase_GetSubDef(const void* owner);   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it writes the out slot only, so VC7.1 knows the def
// pointer's address does not escape the call (the landed 0x00848730 idiom).
#pragma auto_inline(off)
template <> __declspec(noinline) bool CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>* out) const
{
    void* def = Find_CDefClassBase_GetSubDef(this);
    if (!def)
        return false;
    out->Object = (CCreatureDef*)def;
    return true;
}
#pragma auto_inline(on)

class CThing {
public:
    unsigned char _pad00[0x70];
    CDefClassBase* PBaseDef;                    // +0x70 CDefPointer<CThingBaseDef const>::Object
    CCountedDefPointer<CDefClassBase> GetBaseDef() const { return CCountedDefPointer<CDefClassBase>(PBaseDef); }
};

struct CThingFilter_IsAICreatureWillingToAttack { CThingAICreature* Creature;
    bool operator()(CThing* thing) const; };                    // 0x006A7570
struct CThingFilter_IsAICreatureAwareOfMoreGenerous { CThingAICreature* Creature;
    bool operator()(CThing* thing) const { return IsAICreatureAwareOfMoreGenerous_00864600(Creature, thing, false); } };
// Naming (NF570, 2026-12-01): two member-filter calls take their PDB spellings (engine/CThingFilter_IsNot.h and
//   engine/CThingFilter_EnemyCreature.h declare them; row-local respell, NF544-1): ??RCThingFilter_IsNot@@QBE_NABVCThing@@@Z
//   0x006A76A0 (was ??RCThingFilter_IsNot@@QBE_NPBVCThing@@@Z) and ??RCThingFilter_EnemyCreature@@QBE_NABVCThing@@@Z 0x006A7550
//   (was ??RCThingFilter_EnemyCreature@@QBE_NPAVCThing@@@Z): the reference passes the same pointer.
class CThingFilter_IsNot { public: const CThing* Thing;
    bool operator()(const CThing& thing) const; };              // 0x006A76A0
class CThingFilter_IsThingAbleToBeEngagedInCombat { public: CThingAICreature* Creature;
    bool operator()(CThing* thing) const; };                    // 0x006A7580
class CThingFilter_EnemyCreature { public: CThingAICreature* Creature;
    bool operator()(const CThing& thing) const; };                    // 0x006A7550
class CThingFilter_IsNotList { public: void* Things[2];
    bool operator()(CThing* thing) const; };                    // 0x006A7EB0

struct CThingFilter_IsValidAttackTargetForCreature {
    CThingFilter_IsAICreatureWillingToAttack FilterWilling;             // +0x00
    CThingFilter_IsAICreatureAwareOfMoreGenerous FilterAware;           // +0x04
    CThingFilter_IsNot FilterNot;                                       // +0x08
    CThingFilter_IsThingAbleToBeEngagedInCombat FilterAbleToBeEngaged;  // +0x0c
    CThingFilter_EnemyCreature FilterEnemy;                             // +0x10
    CThingFilter_IsNotList FilterNotInList;                             // +0x14
    bool CheckAwareness;                                                // +0x1c
    bool IAmAGhostExclaim;                                              // +0x1d
    bool operator()(CThing* thing) const;
};

bool CThingFilter_IsValidAttackTargetForCreature::operator()(CThing* thing) const
{
    if ((CheckAwareness && !FilterAware(thing)) || !FilterEnemy(*thing) || !FilterWilling(thing) || !FilterNot(*thing)
        || !FilterNotInList(thing) || !FilterAbleToBeEngaged(thing))
        return false;
    CDefPointer<const CCreatureDef> creatureDef;
    thing->GetBaseDef()->GetSubDef(&creatureDef);
    CCreatureDef* def = const_cast<CCreatureDef*>(creatureDef.Object);
    if (IAmAGhostExclaim && !def->AGhostIsWhatIBe) {
        def->Release();
        return false;
    }
    if (!IAmAGhostExclaim && def->AGhostIsWhatIBe) {
        def->Release();
        return false;
    }
    if (def)
        def->Release();
    return true;
}