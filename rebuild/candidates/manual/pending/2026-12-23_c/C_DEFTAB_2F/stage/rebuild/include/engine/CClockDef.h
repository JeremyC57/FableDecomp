#ifndef FABLE_ENGINE_CCLOCKDEF_H
#define FABLE_ENGINE_CCLOCKDEF_H
// CClockDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x01242C34): the definition of a clock. Members and functions from the class record of Ego_r.pdb and FableWin.pdb;
// the map is 12 bytes in Fable.exe (16 in Ego_r.pdb), so HandType stands at +0x34; sizeof 0x38 (GetSizeofClass 0x004E3828).
// Needs FABLE_RETAIL_CCHARSTRING and FABLE_RETAIL_DEF_CLASS_BASE.
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_map.h"
class CPersistContext;
#ifdef _MSC_VER
enum EClockHandType;                                          // the enumerators are not needed here
#else
enum EClockHandType { };
#endif
class CClockDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x004E448D
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004E444B
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004E3828
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x004E4477
    std::map<CCharString, long> Sound;                        // +0x28
    EClockHandType HandType;                                  // +0x34
#ifdef FABLE_RETAIL_CCLOCKDEF_ASSIGN_DECL
    // The assignment as a function of its own (0x004E4450), for the units that call or write it.
    CClockDef& operator=(const CClockDef&);
#endif
};
FABLE_STATIC_ASSERT(sizeof(CClockDef) == 0x38);
FABLE_STATIC_ASSERT(offsetof(CClockDef, HandType) == 0x34);
#endif
