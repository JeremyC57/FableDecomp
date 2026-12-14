// CScriptThing::operator==(const CScriptThing& other) const -- the inline body: compare the two counted pointers' implementations through
// the protected virtual IsEqualTo (slot 78). Ego_r.pdb / FableWin.pdb ??8CScriptThing@@QBE_NABV0@@Z; retail 0x008AAE20 (22 bytes) is
// its one out-of-line copy, which VC7.1 emitted as a pick-any COMDAT in each object that did not inline every use.
// Users (route R-LNK2005-HEADER, pass 33 rows kit g13, 2026-12-14): the owner row 0x008AAE20 and the Codex pass 33 row 0x00E01900
// CQ_TraderEscortScript::MakeTraderComment, which inlines one use and emits the copy (its row-local copy of this text moved here).
// Include after engine/CScriptThing.h (its FABLE_RETAIL_NSCRIPT branch: PImp is the CCountedPointer<CScriptThing> at +0x04).
#ifndef FABLE_ENGINE_CSCRIPTTHINGOPERATOREQ_H
#define FABLE_ENGINE_CSCRIPTTHINGOPERATOREQ_H
#include "engine/CScriptThing.h"

inline bool CScriptThing::operator==(const CScriptThing& other) const {
    return PImp->IsEqualTo(*other.PImp);
}

#endif // FABLE_ENGINE_CSCRIPTTHINGOPERATOREQ_H
