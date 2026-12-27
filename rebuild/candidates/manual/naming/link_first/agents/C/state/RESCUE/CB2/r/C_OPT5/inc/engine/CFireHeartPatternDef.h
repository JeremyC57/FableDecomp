#ifndef FABLE_ENGINE_CFIREHEARTPATTERNDEF_H
#define FABLE_ENGINE_CFIREHEARTPATTERNDEF_H
// Original Ego_r and FableWin class records; retail member offsets verified by CScriptDef construction and reverse array destruction at 00f28f90/00f29530.
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CFireHeartPatternDef : public CSubDefClassBase { public:
#ifndef FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_CTOR
    CFireHeartPatternDef();
#endif
#ifndef FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_COPY
    CFireHeartPatternDef(const CFireHeartPatternDef&);
#endif  // Opt-in (kit C_FILLN_1, row 0x00D34EC0 std::_Construct): the implicit copy constructor, which that row expands.
    CFireHeartPatternDef& operator=(const CFireHeartPatternDef&);
#ifndef FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_DTOR
    virtual ~CFireHeartPatternDef();
#endif  // Opt-in (kit C_SCRIPTHANDLE_3, row 0x00F342B0): no user-declared destructor. Retail stores no table of this class before ~CResource, only CDefPointeeBase's 0x01230BA0, as only the compiler-generated one does.
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    static CDefClassBase* __fastcall Alloc();
    static CCharString __fastcall StatGetTypeName();
    virtual void Transfer(CPersistContext&);
    std::vector<bool,std::allocator<bool> > PadActive; // +0x0028
};
FABLE_STATIC_ASSERT(sizeof(CFireHeartPatternDef) == 0x34);
#endif
