# 00c2cbd0 -- MATCHED (RELOCATION_MATCH, 3 grades this run), B12B run 16
## What made it match
Symptom: retail loads the owner argument AFTER `push esi ; mov esi,ecx ; mov [esp+4],esi` (mov eax,[esp+18h]); every root-ctor
spelling (pass 23: ~20 families/80 receipts) hoisted it above `push esi` (mov eax,[esp+14h]), 10 bytes.
Source form: the owner is NOT a member of the inline root constructor; it is CEventScript's own first member (+0x04) initialised
in the derived init list after the data-less root interface (vtable 0x012B463C: 7 _purecall + deleting dtor; dtor 0x00C2C700 only
stores the vtable). VC7.1 emits the this-spill at the start of the first EH state (root built) and a member init after it keeps
its load below the spill -- exactly the landed libpk siblings 0x00C1F640 CHashedItem and 0x00C1F720..0x00C1FBE0 (same prologue).
Header: add-only opt-in FABLE_RETAIL_LIBPK_EVENT_SCRIPT_OWNER_MEMBER on libpk/CEventScript.h (hdr/README.md).
Self-check: vland strict RELOCATION_MATCH PASS, no WARN/RELOC_/NOT_GENUINE. Test 00c2cbd0_test.cpp (pass-23 fixture adapted) PASS,
and FAILs when the Add call is removed. Pick-any: every function COMDAT with a retail address is EQ: ??1CScriptRoot 0x00C2C700,
??1?$PKCTRList@UCEvent@@ 0x00C2CD90, ??1CEventContainer 0x00C2D030, ??1CFlagOverride 0x00C147D0, ??_GCEventScript 0x00C2D0A0,
??_GCEventContainer 0x00C2D080, ??_GCFlagOverrideBase 0x00C147B0, ??_GCTypedListBase 0x00C09890, ??_GCScriptRoot 0x00C2C710
(pickany_vs_retail.py lists none: none of these is in reloc_bindings; checked with pk_row.py). Also emitted, NO retail address found
(not compared): ??0CEventContainer@@QAE@XZ (xref 0x012B46B8: the only other ctor 0x00C2CFE0 takes an allocator argument, a different
signature), ??0?$PKCTRList@UCEvent@@@@QAE@PAVPKCContainer_00c17b70@@@Z, ??0CTypedListBase@@QAE@XZ, ??1CTypedListBase@@UAE@XZ,
??1CFlagOverrideBase@@UAE@XZ, ??_G?$PKCTRList@UCEvent@@@@UAEPAXI@Z. None is referenced by the leaf. The leaf references none of them
directly (they are reached through the vtable / the funclets).
Second source for the model: retail 0x00C2CD10 = `mov eax,ecx ; mov [eax],12B463Ch ; ret` -- an out-of-line copy of the root's
default ctor (no owner argument, no data), EQ our emitted ??0CScriptRoot@@QAE@XZ (no xrefs; not landed, not in reloc_bindings).
xref 0x012B463C: only 0x00C2C700 (dtor), 0x00C2C710 (??_G), 0x00C2CCE9 (landed dtor 0x00C2CC60), 0x00C2CD10 (this default ctor).
EH tables: retail FuncInfo 0x0136D5D4 (maxState 4): 0->-1 012139DB, 1->0 012139E3, 2->0 012139EB, 3->2 012139F6; ours identical
(-1,0,0,2 in the same funclet order). Ego_r/Ego_d/FableWin name sets: no CEventScript/CScriptRoot/PKCTR* at all (grepped).
Names: descriptive (libpk is in no PDB name set; see Identity). NAME_FIXES.tsv: landed 0x00C2CC60 ??1CEventScript@@QAE@XZ is virtual
(??1CEventScript@@UAE@XZ). Model note for the coordinator: the landed dtor 0x00C2CC60 keeps a local model with m_pOwner in
CScriptRoot (its bytes do not depend on it); the shared header's default branch does the same.

# 00c2cbd0 NOTES (B12B run 16)
Identity: CEventScript::CEventScript(CScriptOwner*) (descriptive; libpk is in no PDB set: fablewin/egod name sets have only
NScript::CQ_GuildTrainingPreMeleeScript whose ctor takes (CScriptDataBase*, CGameScriptInterfaceBase&) and is a game quest script;
the retail body stores vtable 0x012B46FC = ??_7CEventScript@@6B@ bound by the landed dtor 0x00C2CC60 ??1CEventScript, builds the
PKCTRRedblackTree container and CFlagOverride 0x00C2C6B0). Manifest label CQ_GuildTrainingPreMeleeScript_Initialize is propagated.
Lessons: pass 23 tried ~20 families (ctor ref APIs, init-list, dtor visibility, registration via formal = 131B worse, flags) all 132v132 10 bytes.
