# LF14_SCRIPTNAME_1: NEntityEvents::CIsHitEventHitByThingWithScriptName::operator() defines its PDB spelling on the shared filter header, so the eight landed callers that bind that spelling resolve

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF14_SCRIPTNAME_1.tsv`, `logs/edits.patch`). Built at 1a0afc28ba. Gated at 1a0afc28ba: `KIT_LF14_SCRIPTNAME_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00811100 `??RCIsHitEventHitByThingWithScriptName@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z` (was `??RCIsHitEventHitByThingWithScriptName@@QBE_NABUCHitEvent@@@Z`).

**Headers.** No header change. The row uses existing opt-ins only: engine/NEntityEvents_EventFilters.h FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS + FABLE_RETAIL_NENTITYEVENTS_SCRIPTNAME_FILTER (the class, CCharString ScriptName +0, Ego_r.pdb; the call operator declared there), engine/NEntityEvents_CEventHitBase.h (default branch: PHitParams +8), engine/CHitParameters.h (PThingHitting +0x50), engine/CThing.h FABLE_RETAIL_CTHING + _STATEACCESS + _GETSCRIPTNAME (ScriptName +0x74, Dead +0x91; IsDead, GetScriptName) and fable_string.h FABLE_RETAIL_CCHARSTRING + the per-TU FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ (landed form, row 0x005E78F0).

**Row.** 0x00811100 defined the call operator on a made-up global class CIsHitEventHitByThingWithScriptName taking a local CHitEvent by reference, over local CHitRecord / CThing / CCharString / CBasicString / CBaseIntelligentPointer / CIntelligentPointer models. It now defines NEntityEvents::CIsHitEventHitByThingWithScriptName::operator()(const CEventHitBase*) const on the class of engine/NEntityEvents_EventFilters.h (no second model of the class, no local struct left), with the event, hit parameters, thing and string from their shared headers. RELOCATION_MATCH; attempts: the `return a && b && c` form DIFFER (block order and `mov eax,1`), the if / return true form RELOCATION_MATCH.
**Callee respell (same row).** HEAD called the string compare 0x00411570 through a made-up free function ?CompareStrings@@YIJPBD0@Z; the shared fable_string.h calls it by its landed self ?Compare@?$CBasicString@D@@KIJPBD0@Z (HAND map line), so that made-up binding leaves too.
**GetPHitBy.** Retail expands CEventHitBase::GetPHitBy (out of line at 0x00810FC0, its own landed row) in this function, because both sit in one unit (`mov eax,[ecx+8] ; lea ecx,[eax+50h] ; call 0x00A01B50`). A visible inline GetPHitBy body here emits a pick-any ?GetPHitBy@CEventHitBase@NEntityEvents@@QBEPAVCThing@@XZ copy beside the out-of-line home (tried: pk EQ, but a second definer of a NODUPLICATES home), so the row reads PHitParams->GetPThingHitting() in place, the same expression and the same bytes; the source comment says so.
**Binders.** reloc_bindings and the census cache: no row binds the old spelling (its only occurrence is the row's own self). The PDB spelling is already the census reference of eight landed rows: the GetEvent instances 0x008D4840, 0x008D48F0, 0x008D49B0, 0x008D4A90, 0x008D4B50, 0x008D4C10, 0x008D4CD0 and the CFilter_Bind4 operator 0x008D45A0. Before this kit no row defined it, so those references were unresolved.
**COMDATs gained (object diff, HEAD v new).** Pick-any inline bodies with no retail address (CCharString::operator==(const char*) / (const CCharString&), CThing::IsDead / GetScriptName, CIntelligentPointer<CThing>::Get, CCountedPointer<CHitParameters>::operator->, CHitParameters::GetPThingHitting) and CBasicString<char>::operator==(const CBasicString&), pk EQ to its home 0x004A93C0 (the FORCEINLINE_EQ copy the landed 0x005E78F0 also emits). The made-up local COMDATs leave.
**Flags.** Default flags, no pragma, as at HEAD.
**Ownership.** link_first ownership; LF14.

**Link items cleared (1).** group 3 (unresolved): ??RCIsHitEventHitByThingWithScriptName@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z (target 0x00811100) gains its definer, so the eight landed callers' references resolve; the made-up self spelling and the made-up callee binding ?CompareStrings@@YIJPBD0@Z -> 0x00411570 leave.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00811100 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NEntityEvents::CIsHitEventHitByThingWithScriptName::operator() defines its PDB spelling on the shared filter header, so the eight landed callers that bind that spelling resolve, 1 rows, 1 tracker moves (LF3 kit LF14_SCRIPTNAME_1)`
- Body: `The script-name hit filter (true when the filter's script name is empty or the hitting thing is alive and has that name) takes its PDB spelling on the shared NEntityEvents filter class, so the eight GetEvent instances and filter that call it by that name link to it. Built at 1a0afc28ba: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
