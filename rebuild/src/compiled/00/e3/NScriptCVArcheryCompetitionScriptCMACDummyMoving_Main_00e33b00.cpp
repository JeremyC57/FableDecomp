// NScript::CV_ArcheryCompetitionScript::CM_AC_DummyMoving::Main() -- create the moving straw dummy and copy entity data
// Leaf: ?Main@CM_AC_DummyMoving@CV_ArcheryCompetitionScript@NScript@@EAEXXZ
// Naming wave 35: identity reg 00e32796 "M_AC_DummyMoving" in 00e32540; Alloc 00e33a20; vtable 012e3140 slot 1; PDB ?Main@CM_AC_DummyMoving@CV_ArcheryCompetitionScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CM_AC_DummyMoving::Main (wave3/labels_alloc.tsv); PDB ?Main@CM_AC_DummyMoving@CV_ArcheryCompetitionScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CM_AC_DummyMoving@@UAEXXZ`; the PDB member since then.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_ArcheryCompetitionScript.h"
// Expanded in this function; the shared header only declares it (home 0x004AA930)
inline void CScriptThing::SetDataString(const CCharString& data)
{
    CScriptThing* thing = PImp.operator->();
    if (thing)
        thing->SetDataString(data);
}

void NScript::CV_ArcheryCompetitionScript::CM_AC_DummyMoving::Main()
{
    CScriptThing dummy = Game->CreateObjectOnEntity("OBJECT_STRAW_DUMMY_01", Me, "AC_DummyMoving");
    dummy.SetDataString(Me.GetDataString());
}
