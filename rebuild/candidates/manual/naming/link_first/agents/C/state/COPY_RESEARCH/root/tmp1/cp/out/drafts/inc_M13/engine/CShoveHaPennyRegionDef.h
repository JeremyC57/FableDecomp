#ifndef FABLE_ENGINE_CSHOVEHAPENNYREGIONDEF_H
#define FABLE_ENGINE_CSHOVEHAPENNYREGIONDEF_H
// CShoveHaPennyRegionDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x0124383C): one region of the shove ha'penny board. Members and functions
// from the class record of Ego_r.pdb and FableWin.pdb; sizeof 0x30 (GetSizeofClass 0x004EAFA3). Both records mark the constructors, the destructor and
// the assignment as compiler-generated, so the class declares none.
// Needs FABLE_RETAIL_DEF_CLASS_BASE (engine/CSubDefClassBase.h).
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CSHOVEHAPENNYREGIONDEF_ASSIGN_MEMBERS
#include "fable_compiler.h"
#endif
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CShoveHaPennyRegionDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x007D0070
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004EAFC9
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004EAFA3
    float Start;                                              // +0x28
    float Score;                                              // +0x2c
#ifdef FABLE_RETAIL_CSHOVEHAPENNYREGIONDEF_COPY_FORCEINLINE
    // Inline-budget opt-in (row 0x004EAF7E std::_Construct): the body of the compiler's own copy constructor, forced; Fable.exe expands it there.
public:
    FABLE_FORCEINLINE CShoveHaPennyRegionDef(const CShoveHaPennyRegionDef& other) : CSubDefClassBase(other), Start(other.Start), Score(other.Score) { }
#endif
#ifdef FABLE_RETAIL_CSHOVEHAPENNYREGIONDEF_ASSIGN_MEMBERS
    // Inline-budget opt-in (row 0x007D2260 std::vector::erase, whose __copy 0x007D14B0 expands the whole copy at every element): the compiler's own
    // assignment with the member copy of CDefClassBase written here. Through CDefClassBase::operator= the unit also holds a copy of that function with
    // CResource's part expanded (102 bytes); the one in Fable.exe, 0x00431F10, calls it (77 bytes).
public:
    FABLE_FORCEINLINE CShoveHaPennyRegionDef& operator=(const CShoveHaPennyRegionDef& other)
    {
        CDefPointeeBase::operator=(other);
        PDefManager = other.PDefManager;
        GlobalIndex = other.GlobalIndex;
        Setup = other.Setup;
        Template = other.Template;
        DefaultValsApplied = other.DefaultValsApplied;
        Start = other.Start;
        Score = other.Score;
        return *this;
    }
#endif
#ifdef FABLE_RETAIL_CSHOVEHAPENNYREGIONDEF_ASSIGN_FORCEINLINE
    // Inline-budget opt-in (row 0x007D24F0 std::vector::_M_fill_insert): the body of the compiler's own assignment, forced; Fable.exe expands it in the fill loop.
public:
    FABLE_FORCEINLINE CShoveHaPennyRegionDef& operator=(const CShoveHaPennyRegionDef& other) { CDefClassBase::operator=(other); Start = other.Start; Score = other.Score; return *this; }
#endif
};
FABLE_STATIC_ASSERT(sizeof(CShoveHaPennyRegionDef) == 0x30);
#endif
