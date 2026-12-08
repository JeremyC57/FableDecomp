# B12B run-6 landing, 2026-12-08 (Account B): 0x006B97E0 CFactionManager::CFactionManager(const CWorld&)

`??0CFactionManager@@QAE@ABVCWorld@@@Z` (FableWin.pdb 0x02442B40, one PDB set; the catalog label CWorld_InitFactions was a forge autoname).
RELOCATION_MATCH + test PASS, strict headers; 41 grades over runs 3-6. One warning, RELOC_NAME on 0x006BAA70: the landed row there is named
OnDie, but Ego_r + FableWin name it `?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z` (queued in NAME_FIXES_QUEUE, acctB_b12b7).

Pick-any: every copy the leaf references equals retail (pickany + a hand list): GetDef<CFactionDef> 0x006B9D90 (108 B, with the existing
FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD, the landed 0x00410890 recipe), vector<pair<ulong, CCountedPointer<CFaction>>>::_M_insert_overflow
0x006BAA90 (240 B, with the existing FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N + STLP_DESTROY_AUX_NOINLINE_FASTCALL) and its helpers
0x006B8DA0 / 0x006B8DE0 / 0x004AD9E0. Four unreferenced copies differ and are bound at HEAD by landed owners: debt, on a `// Pick-any:`
line (0x004292C0, 0x004294E2, 0x009E6530, 0x0042AAB3).
Loop form: FableWin 0x02442B40 shows the for-scope macro (`if(false){} else for`) on all four loops; the source spells them that way
(`// Loop form:` line; sourced, so no Inferred line).

Headers (add-only, behind new switches; pin_asserts 0): engine/CDefinitionManager.h FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE,
engine/CFaction.h FABLE_RETAIL_CFACTION_CTOR_NAME / _SETRELATIONS_INLINE, engine/CDefString.h FABLE_RETAIL_CDEFSTRING_GETCRC,
fable_definition_table.h FABLE_RETAIL_CDEFSTRINGTABLE_GETSTRINGCRC (evidence in HEADERS_006b97e0.md). A sample of 26 includers (all 15
CFaction.h users plus random CDefinitionManager.h / CDefString.h / fable_definition_table.h users) regrades RELOCATION_MATCH / MATCH PASS;
six of them fail strict HEADER_POLICY only on their own local models, unchanged (non-strict PASS).

Debt for the object-mode build: faction_manager's TU would need two CRC Calc bodies (same-TU 0x006B9610 is landed on CCRC_PASS22_BODY;
this row uses CCRC_ORIGINAL_TYPED_LOOP_PASS27 + CCHARSTRING_GETASCHARARRAY_NULLRETURN). 0x0129A168 is bound as both g_CRCTable and CRC32TAB.
