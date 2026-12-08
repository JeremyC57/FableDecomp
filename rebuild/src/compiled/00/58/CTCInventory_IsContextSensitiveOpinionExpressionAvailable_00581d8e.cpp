#pragma optimize("s", on)
// CTCInventory::IsContextSensitiveOpinionExpressionAvailable() const -- true when any context-sensitive slot holds an item of the opinion-expression type (6)
// Leaf: ?IsContextSensitiveOpinionExpressionAvailable@CTCInventory@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00581D8E, length 77 bytes; size-optimised TU ("s").
// Callees: CTCInventoryItem::GetContextSensitiveType(long) 0x005D9B90 (static __fastcall, item def index in ecx).
// Name (NFB9 2026-12-08, run inv581; was ?IsContextSensitiveOpinionExpressionAvailable@CTCInventory@@QAE_NXZ, non-const, on a local `this` model):
//   Ego_r.pdb, FableWin.pdb and Ego_d.pdb all spell it ?IsContextSensitiveOpinionExpressionAvailable@CTCInventory@@QBE_NXZ (const); engine/CTCInventory.h
//   declares it const. Retail callers: none landed (agent T1B6's 0x0062A180 calls it const).
// Shape: the shared header's complete class (FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22, the 0x00591B7F UpdateContextSensitiveItems recipe):
//   ContextSensitiveItems is the STLport vector<long> at +0x154; size() is re-evaluated each pass and the element is re-indexed through
//   `*(begin() + n)` (STLport operator[]), so retail scales the index on its own (`shl ecx,2 ; [ecx+eax]`) and re-reads it for the call.
//   The found exit is placed after the `ret` (`mov al,1 ; jmp`). EContextSensitiveType from engine/CContextSensitiveItemDef.h (Ego_d.pdb enum 0x14CA0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCINVENTORYITEM_FLAT_GETCONTEXTSENSITIVETYPE   // NF302: ?GetContextSensitiveType@CTCInventoryItem@@SI?AW4EContextSensitiveType@@J@Z (both PDBs)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CContextSensitiveItemDef.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"

bool CTCInventory::IsContextSensitiveOpinionExpressionAvailable() const
{
    for (unsigned long i = 0; i < ContextSensitiveItems.size(); ++i) {
        if (ContextSensitiveItems[i] > 0 &&
            CTCInventoryItem::GetContextSensitiveType(ContextSensitiveItems[i]) == CONTEXT_SENSITIVE_OPINION_EXPRESSION)
            return true;
    }
    return false;
}
