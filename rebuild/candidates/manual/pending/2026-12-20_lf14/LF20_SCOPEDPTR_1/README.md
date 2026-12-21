# LF20_SCOPEDPTR_1: The two ?SetData@T@@ stand-ins become boost::scoped_ptr<CPlayerManager>::reset and boost::scoped_ptr<CDisplayEngine>::reset (FableWin), each placed by its one caller's Ego_r-typed member; InitPlayerManager moves onto the shared headers and both callers bind the boost spellings (group-1 collision cleared, two unresolved bindings resolved)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF20_SCOPEDPTR_1.tsv`, `logs/edits.patch`). Built at 70e6320785. Gated at 70e6320785: `KIT_LF20_SCOPEDPTR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x004193A0 `?reset@?$scoped_ptr@VCPlayerManager@@@boost@@QAEXPAVCPlayerManager@@@Z` (was `?SetData@T@@QAEXPAUObj@@@Z`), 0x0041940C `?reset@?$scoped_ptr@VCDisplayEngine@@@boost@@QAEXPAVCDisplayEngine@@@Z` (was `?SetData@T@@QAEXPAUObj@@@Z`); binders 0x0041732A `?InitPlayerManager@CMainGameComponent@@IAEXXZ` and 0x00417418 `?InitDisplayEngine@CMainGameComponent@@IAEXXZ` (selves unchanged): their reset calls bind the boost spellings (were the unresolved global-namespace `?reset@?$scoped_ptr@VCPlayerManager@@@@QAEXPAVCPlayerManager@@@Z` / `?reset@?$scoped_ptr@VCDisplayEngine@@@@QAEXPAVCDisplayEngine@@@Z`).

**Headers.** none. The selves use boost/scoped_ptr.h (FABLE_RETAIL_SCOPED_PTR + FABLE_RETAIL_SCOPED_PTR_RESET, explicit instantiation, the landed 0x004193E8 form) with engine/CPlayerManager.h (FABLE_RETAIL_CPLAYERMANAGER) / engine/CDisplayEngine.h (FABLE_RETAIL_CDISPLAYENGINE_INITENGINE_PASS27, the CBaseClass virtual destructor); the binders use scoped_ptr's out-of-line reset declaration (FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30, as 0x0041735A InitWorld).

**Basis (main ruling, scope note): one PDB, placed by the callers.** The four scoped_ptr resets are byte-identical, so the bytes do not place the instances. Each self has exactly one caller, whose member type the Ego_r layout fixes (+0x1C PPlayerManager, +0x28 PDisplayEngine), FableWin's proc order agrees with retail's address order around the two landed resets, and curbind finds no other binder. One-PDB names: no descriptive_names lines.
**Third identical body.** identscan also finds 0x0042FD58 (23 bytes, same instructions): no E8/E9 callers, no absolute references, no row. Not taken (main).
**0x0041732A, full port.** The row-local CMainGameComponent / CPlayerManager / CGameDefinitionManager / global scoped_ptr models leave for engine/CMainGameComponent.h (CTOR + INIT_PASS30 opt-ins: PPlayerManager boost::scoped_ptr<CPlayerManager> +0x1C), engine/CPlayerManager.h and engine/CGameDefinitionManager.h; the size-TU pragma follows the includes. RELOCATION_MATCH; the object's .text section is the same size and checksum as HEAD's, alignment 1 as at HEAD; only the reset relocation's spelling changes. No new COMDATs.
**0x00417418, minimal edit (main: fine).** Only the row-local `template<class T> struct scoped_ptr` leaves: PDisplayEngine becomes boost::scoped_ptr<CDisplayEngine> from boost/scoped_ptr.h (out-of-line reset declaration), and `PDisplayEngine.ptr->Init()` becomes `PDisplayEngine->Init()`. Its local CMainGameComponent / CDisplayEngine (donor) models are pre-existing: no class is added. RELOCATION_MATCH. The object gains one unreferenced pick-any copy ??C?$scoped_ptr@VCDisplayEngine@@@boost@@QBEPAVCDisplayEngine@@XZ (3 bytes; no retail home in reloc_bindings / self_symbols: an unreached no-home copy); the pre-existing NEQ GetWidth copy is unchanged.
**Follow-up.** Port 0x00417418's donor CMainGameComponent / CDisplayEngine models onto engine/CMainGameComponent.h (PDisplayEngine is typed there only under the EVENTPACKAGES opt-in).
**Selves.** The landed 0x004193E8 form, but with HEAD's `#pragma optimize("s", on)` after the includes instead of a `// Flags: /Os` line (the catalog flags stay as HEAD's); both probes grade MATCH; .text alignment 1 at HEAD and in the kit. The scoped_ptr ctor / dtor / swap / checked_delete pick-any copies the explicit instantiation emits are unreached and have no retail home, as in 0x004193E8's object.
**Exact binders.** curbind (current-sha): 0x004193A0 <- 0x0041732A only, 0x0041940C <- 0x00417418 only; both are kit rows. ?SetData@T@@QAEXPAUObj@@@Z has no definer or binder left. Nothing LEFT.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (3).** group 1 collision cleared: ?SetData@T@@QAEXPAUObj@@@Z (0x004193A0, 0x0041940C both leave for their FableWin spellings; no definer left); unresolved bindings resolved: 0x0041732A -> 0x004193A0 and 0x00417418 -> 0x0041940C (were the global-namespace ?reset@?$scoped_ptr@VCPlayerManager@@@@... / ?reset@?$scoped_ptr@VCDisplayEngine@@@@... spellings).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 004193a0 split_unknown -> agree_pdb; 0041940c split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two ?SetData@T@@ stand-ins become boost::scoped_ptr<CPlayerManager>::reset and boost::scoped_ptr<CDisplayEngine>::reset (FableWin), each placed by its one caller's Ego_r-typed member; InitPlayerManager moves onto the shared headers and both callers bind the boost spellings (group-1 collision cleared, two unresolved bindings resolved), 4 rows, 2 tracker moves (LF3 kit LF20_SCOPEDPTR_1)`
- Body: `The player-manager and display-engine smart-pointer resets take their real names, boost::scoped_ptr<CPlayerManager>::reset and boost::scoped_ptr<CDisplayEngine>::reset, and the two game-component initialisers that call them bind those names. Built at 70e6320785: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
