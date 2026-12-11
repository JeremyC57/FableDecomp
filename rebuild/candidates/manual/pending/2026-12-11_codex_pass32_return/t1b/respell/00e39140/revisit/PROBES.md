# Revisited NullString binder 00E39140

The VC7.1 13.10.3077 build reproduces the 967-byte primary and all 37 operand identities. All 80 emitted vtable entries match the corresponding native slots. The archived object emitted 79 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The 79-slot CScriptThing and ordinary copy constructor replace 73 placeholder slots and the synthetic InlineCopy constructor. The null MsgWhoKilledMe return now copies *this. The shared string equality and Compare match 88 and 40 bytes. The actual CBaseClass slot selects 004371F0. Its other same-symbol copy at 0099A470 differs. The separately emitted MsgWhoKilledMe still expands its copy constructor where its native 004ABE60 owner calls 004ABE90.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.

FableWin 018C6E60 checks PImp.IsNull, reports an invalid script thing from script_thing.hpp line 65, then calls the CScriptThing copy constructor on *this. The original error message, filename and empty condition are shared with GetDataString. Three release representations of that debug report preserve the accepted primary and leave the same 57-byte selectable helper against 40 native bytes. See ../../00df6010/revisit/ORIGINAL_SOURCE_SITES.tsv and the direct original operand evidence in this row.

The final native return ends at 004ABE87 inclusive, followed by eight INT3 bytes before 004ABE90. The null-arm call opcode at 004ABE6F owns the operand at +0x10 and targets that separate CScriptThing copy constructor.

The watch now uses its complete shared quest class and the original reference-valued Game. OWNER_HEADER_REGRADE.tsv compares every emitted external code or data section with the prior typed watch, including each relocation. SHARED_VTABLE.tsv retains all 80 verified slots. The separate 004ABE60 owner now emits the exact 40-byte method and actual copy operand. The watch still emits its own 57-byte selection. The original FableWin counted-pointer null check, pointer access and copy each check Data/Info consistency; restoring those checks in dead release arms leaves that selection unchanged.

The real watch functions were physically linked and tested over 248 paths per linked program. They cover cancellation at every reachable thread check, zero through two frames before a kill, unknown and hero killers, an enemy that dies before a kill, a previously granted or new card, region/experience bookkeeping and balanced handle references. The two linkers both select the native 40-byte MsgWhoKilledMe when the sibling owner is first and the individual watch’s 57-byte copy when it is first. See ../../004abe60/WATCH_GROUP_LINKS.tsv.
