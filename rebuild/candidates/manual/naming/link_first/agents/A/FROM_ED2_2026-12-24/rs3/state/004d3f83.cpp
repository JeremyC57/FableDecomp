// COpinionOfHeroDef::COpinionOfHeroDef() -- default constructor: the CSubDefClassBase base, the vtable, then the CDefIndex member's default
// Leaf: ??0COpinionOfHeroDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D3F83, 22 bytes, thiscall, plain `ret` (size-optimised module).
// Identity (proven): stores vtable 0x0123B59C (RTTI .?AVCOpinionOfHeroDef@@); Ego_r.pdb COpinionOfHeroDef: ThreatenGift (CDefIndex) at +0x28.
// Callees: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0.
// Shape (family M031, representative 0x0044C213): `optimize("s", on)` -- the base constructor out of line, the vtable store,
//   then the member's inline default constructor as a size-form store (`and dword ptr [esi + 0x28], 0`).
#pragma optimize("s", on)
class CDefinitionManager;
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CResource.h"
class CCharString;
class CDataInputStream;
class CDataOutputStream;
class CDefClassBase;
class CDefString;
class CPersistContext;
class CValidateDefinitionInitBase;
template<class,class,class> class CVectorMap;
template<class,class> class CKeyPairCompareLess;

#pragma pack(push, 1)
class __declspec(novtable) CDefClassBase : public CResource { public: class CSubDefInfo; 
public:
    // slot 0: the implicit destructor, 0x0042DAB0
    virtual bool UnloadResource();                                                             // slot 2  0x009ACE90
    virtual CDefString GetInstantiationName() const;                                           // slot 10  0x0042DA10
    virtual void SetInstantiationName(CDefString);                                             // slot 11  0x0042DA20
    virtual void AddSubDef(const CCharString &, long, long);                                   // slot 12  0x0042DA30
    virtual void RemoveSubDef(const CCharString &);                                            // slot 13  0x0042DA40
    virtual CDefClassBase::CSubDefInfo *GetPSubDefInfo(const CCharString &);                   // slot 15  0x0042DA50
    virtual const CDefClassBase::CSubDefInfo *GetPSubDefInfo(const CCharString &) const;       // slot 14  0x0042DA60
    virtual bool IsParentDef() const;                                                          // slot 16  0x0042DA70
    virtual void PostTransfer();                                                               // slot 17  0x0042DA80
    virtual void Transfer(CPersistContext &) = 0;                                              // slot 18
    virtual void Copy(const CDefClassBase *) = 0;                                              // slot 19
    virtual unsigned long GetSizeofClass() = 0;                                                // slot 20
    virtual void InternalSaveBinary(CDataOutputStream &);                                      // slot 21  0x009ACAB0
    virtual void InternalLoadBinary(CDataInputStream &);                                       // slot 22  0x009ACB20
    virtual void Validate(const CValidateDefinitionInitBase &, const CCharString &) const;     // slot 23  0x0042DA90
    virtual CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > *GetPSubDefInfoMap(); // slot 24  0x0042DAA0
public:
    CDefinitionManager* PDefManager;                      // +0x1c
    unsigned long GlobalIndex;                            // +0x20
    unsigned char Setup : 1;                              // +0x24
    unsigned char Template : 1;
    unsigned char DefaultValsApplied : 1;
};
#pragma pack(pop)
class CSubDefClassBase : public CDefClassBase {
public:
    // slot 0: the implicit destructor, 0x0044F620
public:
    CSubDefClassBase();                                   // 0x0044C0C0
};
class CDefIndex { public: CDefIndex() : Val(0) { } long Val; };   // Ego_r.pdb { long Val; }; FableWin.pdb ??0CDefIndex@@QAE@XZ
class COpinionOfHeroDef : public CSubDefClassBase {
public:
    // slot 0: the implicit destructor, 0x004D83EF
    virtual void Transfer(CPersistContext &);                                                  // slot 18  0x004DE36B
    virtual void Copy(const CDefClassBase *);                                                  // slot 19  0x004E0667
    virtual unsigned long GetSizeofClass();                                                    // slot 20  0x004D3F99
public:
    COpinionOfHeroDef();
    CDefIndex ThreatenGift;                               // +0x28
    bool WillAttackCriminals;                             // +0x2c
    long Personality;                                     // +0x30
    long ReactionMask;                                    // +0x34
    long DeedMask;                                        // +0x38
};
COpinionOfHeroDef::COpinionOfHeroDef()
{
}