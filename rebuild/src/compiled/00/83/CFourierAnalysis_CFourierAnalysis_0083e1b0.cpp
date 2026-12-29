// CThingScriptUIDReplacer::GetReplacedUIDScript() const -- the script with the replaced unique identifiers (ReplacedUIDScript, +0x00).
// Leaf: ?GetReplacedUIDScript@CThingScriptUIDReplacer@@QBEABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083E1B0. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThingScriptUIDReplacer.h"

const CCharString& CThingScriptUIDReplacer::GetReplacedUIDScript() const
{
    return ReplacedUIDScript;
}
