#ifndef FABLE_ENGINE_CCARDDEF_H
#define FABLE_ENGINE_CCARDDEF_H
// Retail model (chunk 1015, row 0x004FA0A9): RTTI .?AVCCardDef@@ : CParentDefClassBase : CDefClassBase (ghidra_out/rtti_bases.tsv), vtable
// 0x01243A44 (rebuild/manifest/rtti-vtables.tsv: slot 18 Transfer 0x004ec0b3, 19 Copy 0x004ec0f0, 20 GetSizeofClass 0x004ec0af).
// Members: Ego_r.pdb CCardDef (72 bytes), retail offsets = Ego_r - 4 after the 0x39-byte retail CParentDefClassBase
//   (STLport vectors 12 bytes); sizeof 0x44 = the element stride of TransferVectorOfSubComponents<CCardDef> 0x004FA0A9.
// Implicit constructor and destructor (0x004FA15C CParentDefClassBase() + vtable 0x01243A44 store, 0x004FA17C ~CParentDefClassBase).
// Virtual overrides: Ego_r.pdb / FableWin.pdb ?Transfer@CCardDef@@UAEXAAVCPersistContext@@@Z, ?Copy@CCardDef@@UAEXPBVCDefClassBase@@@Z,
//   ?GetSizeofClass@CCardDef@@UAEKXZ (declarations only). Needs FABLE_RETAIL_DEF_CLASS_BASE (the retail def chain).
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error engine/CCardDef.h is the retail def model: define FABLE_RETAIL_DEF_CLASS_BASE before including it
#else
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
class CPersistContext;
#if defined(_MSC_VER) && defined(FABLE_RETAIL_CCARDDEF_CTOR_PASS29)
// Fidelity: scaffolding, not retail. The member that emits the CCardDef vtable
// uses the size mode of 004ec0d4, its physical 28-byte scalar deleting destructor.
#pragma optimize("s", on)
#endif
class CCardDef : public CParentDefClassBase {
public:
#ifdef FABLE_RETAIL_CCARDDEF_CTOR_PASS29
    CCardDef();
#ifdef FABLE_RETAIL_CCARDDEF_COPY_EMISSION_PASS33
    CCardDef(const CCardDef& other);
#endif
#ifdef FABLE_RETAIL_CCARDDEF_VALUE_ASSIGNMENT_PASS33
    // All three PDBs name the CCardDef assignment. The card draw copies
    // the resource and definition fields inline, then assigns the vector.
    CCardDef& operator=(const CCardDef& other)
    {
        CDefPointeeBase::operator=(other);
        PDefManager = other.PDefManager;
        GlobalIndex = other.GlobalIndex;
        Setup = other.Setup;
        Template = other.Template;
        DefaultValsApplied = other.DefaultValsApplied;
        InstantiationName = other.InstantiationName;
        SubDefInfoMap = other.SubDefInfoMap;
        CardName = other.CardName;
        CardVal = other.CardVal;
        return *this;
    }
#endif
#endif
#ifdef FABLE_RETAIL_CCARDDEF_COPY_FORCEINLINE
    // Opt-in, inline budget (row 0x004EC08A and the vector rows of the element): scaffolding, not retail: the bodies of the copy constructor and the assignment, which are the
    // compiler's own (both PDBs), VC7.1 calls them, where Fable.exe expands them.
    FABLE_FORCEINLINE CCardDef(const CCardDef& other) : CParentDefClassBase(other), CardName(other.CardName), CardVal(other.CardVal) { }
    FABLE_FORCEINLINE CCardDef& operator=(const CCardDef& other)
    {
        CParentDefClassBase::operator=(other);
        CardName = other.CardName;
        CardVal = other.CardVal;
        return *this;
    }
#endif
    virtual void Transfer(CPersistContext&);                 // slot 18
    virtual void Copy(const CDefClassBase*);                 // slot 19
    virtual unsigned long GetSizeofClass();                  // slot 20
    long          CardName;                                 // +0x3C
    long          CardVal;                                  // +0x40
};
#ifdef FABLE_RETAIL_CCARDDEF_CTOR_PASS29
#ifdef FABLE_RETAIL_CCARDDEF_COPY_EMISSION_PASS33
// FableWin 01C3FF35 and Ego_r 00507DD7 identify the ordinary copy constructor.
// Its size-mode placement copy emits the 28-byte scalar deleting destructor at
// 004EC0D4. The default constructor at 007D7A00 expands both base constructors.
inline CCardDef::CCardDef(const CCardDef& other)
    : CParentDefClassBase(other), CardName(other.CardName), CardVal(other.CardVal)
{
}
template void std::_Construct<CCardDef, CCardDef>(CCardDef*, const CCardDef&);
#ifdef _MSC_VER
#pragma optimize("t", on)
#endif
#endif
inline CCardDef::CCardDef() {}
#endif
#if defined(_MSC_VER) && defined(FABLE_RETAIL_CCARDDEF_CTOR_PASS29)
#pragma optimize("", on)
#endif
FABLE_STATIC_ASSERT_AT(24, sizeof(CCardDef) == 0x44);
#endif // FABLE_RETAIL_DEF_CLASS_BASE
#endif // FABLE_ENGINE_CCARDDEF_H
