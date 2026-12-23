# E2_HOME_1: 39 landed functions become pick-any homes

Account A kit (editor ED2). Rows of the research list RS4, groups HOME and HOME_SAME (`name_risk/research/RS4`). 39 rows; no header, flag, test, table line or function name changes.
Built with `respell_batch.py prep / build --model` at c05424b47c. Strict leaf and the behaviour tests ran there. The other checks ran at e5ace8ed63; none of the 39 rows and no shared header changed in between.

## 1. What changes, and why

**Problem.** Each of these functions is landed as a strong definition, while other landed objects hold pick-any copies of it. The link then reports a double definition. In retail these were inline functions of a header (or written by the compiler), so every object had a pick-any copy.

**Edit.** The definition in the landed row becomes `inline`, and a small helper in an anonymous namespace refers to it, so that the object still emits it. This is the confirmed rule 3 form (a), "inline + address-of scaffolding helper". The helper is never called. In 24 rows it stands between `#pragma inline_depth(0)` and `#pragma inline_depth()`, so that it refers to the function instead of expanding it.

**Home changes: 39 pick-any homes**, listed here with the line of `coordinator/kit/obj_homes.py`. 38 of them are in HOME_CHANGE.tsv (all on the MAY list of 2026-12-23); 0x005B12F4 is a template member.
The last column counts the differing copies that stay in other landed objects, in brackets those that the code there uses.

| Home | Function | Why it may be pick-any | obj_homes.py | Differing copies (used) |
|---|---|---|---|---|
| 0x004159B0 | `??0CGameEvent@@QAE@J@Z` | place in another object | INLINE: Ego_r: main_game_component.obj; FableWin: main_game_component.obj; place 0047d21c in tc_in_game_menu.obj (Ego_r) | 8 (0) |
| 0x004159E0 | `?AddUBYTE@CGameEvent@@QAEXE@Z` | place in another object | INLINE: Ego_d: main_game_component.obj; Ego_r: main_game_component.obj; FableWin: main_game_component.obj; place 0048dd94 in subtitle_renderer.obj (Ego_r) | 2 (0) |
| 0x00415BF0 | `?GetHeight@CSurface@@QBEKXZ` | place in another object | INLINE: Ego_d: main_game_component.obj; Ego_r: main_game_component.obj; FableWin: main_game_component.obj; place 009f36e0 in lib_surface.obj (Ego_r) | 7 (1) |
| 0x00419220 | `??0CGameEventPackage@@QAE@XZ` | place in another object | INLINE: Ego_d: main_game_component.obj; Ego_r: main_game_component.obj; FableWin: main_game_component.obj; place 009f1a80 in lib_game_event.obj (Ego_r) | 1 (0) |
| 0x0041C850 | `??0CPixelFormat@@QAE@JJJJ@Z` | only object has nothing to do with the class (main) | LOOK: FableWin: ui_manager.obj | 1 (1) |
| 0x0041C930 | `??0CSoundInit@@QAE@XZ` | place in another object | INLINE: Ego_d: thing_object.obj; Ego_r: creature_action_base.obj; FableWin: thing_object.obj; place 005e5f30 in tc_quest_completion_ui.obj (Ego_r) | 12 (1) |
| 0x00429880 | `?GetRGBColour@CRGBFloatColour@@QBE?AVCRGBColour@@XZ` | place in another object | INLINE: Ego_d: ui_component.obj; FableWin: ui_component.obj; place 00570332 in tc_inventory_experience.obj (FableWin) | 5 (0) |
| 0x00429E29 | `??0CUIState@NUISystem@@QAE@ABV01@@Z` | place in another object | INLINE: Ego_r: ui_manager.obj; FableWin: ui_manager.obj; place 005331a0 in ui_component.obj (Ego_r) | 5 (5) |
| 0x0042BE50 | `??0CAction@NUISystem@@QAE@XZ` | place in another object | INLINE: Ego_r: ui_manager.obj; FableWin: tc_in_game_menu.obj; place 00544c10 in ui_spell_container_list.obj (Ego_r) | 12 (6) |
| 0x00434840 | `?Open@CFadeInFadeOutBase@@QAEXMMVCRGBColour@@@Z` | two builds, two objects | INLINE: Ego_d: subtitle_renderer.obj; Ego_r: display_engine.obj; FableWin: subtitle_renderer.obj | 1 (1) |
| 0x004348D0 | `?GetFadeInOutAlpha@CFadeInFadeOutBase@@QBEMXZ` | two builds, two objects | INLINE: Ego_d: subtitle_renderer.obj; Ego_r: display_engine.obj; FableWin: subtitle_renderer.obj | 1 (1) |
| 0x00436560 | `??0CFadeInFadeOutBase@@QAE@XZ` | place in another object | INLINE: Ego_r: display_engine.obj; FableWin: subtitle_renderer.obj; place 00434e10 in display_engine.obj (FableWin) | 1 (0) |
| 0x0044C32D | `??0CCreatureStatsDef@@QAE@XZ` | place in another object | INLINE: FableWin: definition_manager.obj; place 006765a0 in creature_def.obj (FableWin) | 1 (0) |
| 0x0046F6AF | `??4CLensFlareElementDef@@QAEAAV0@ABV0@@Z` | compiler-generated in both PDBs (main) | LOOK: Ego_r: definition_manager.obj; FableWin: definition_manager.obj | 1 (0) |
| 0x0046F6DC | `??0CLensFlareElementDef@@QAE@ABV0@@Z` | compiler-generated in both PDBs (main) | LOOK: Ego_r: definition_manager.obj; FableWin: definition_manager.obj | 1 (1) |
| 0x0047CFEE | `?SetAsStarting3DRendering@CWorld@@QAEXXZ` | place in another object | INLINE: FableWin: tc_in_game_menu.obj; place 004a3740 in world.obj (FableWin) | 1 (0) |
| 0x00485CF1 | `??1CPersistContextReadSection@@QAE@XZ` | place in another object | INLINE: Ego_r: tc_in_game_menu.obj; FableWin: tc_in_game_menu.obj; place 005253f0 in thing_manager.obj (Ego_r) | 1 (0) |
| 0x0048DB13 | `?IsPerformingRegionLoad@CWorld@@QBE_NXZ` | place in another object | INLINE: Ego_d: subtitle_renderer.obj; Ego_r: subtitle_renderer.obj; FableWin: subtitle_renderer.obj; place 005e78f0 in tc_quest_completion_ui.obj (Ego_r) | 4 (1) |
| 0x0048DB35 | `?IsSubtitlingEnabled@CUserProfileManager@@QBE_NXZ` | place in another object | INLINE: Ego_d: subtitle_renderer.obj; FableWin: subtitle_renderer.obj; place 006286f0 in movie_player_helper.obj (FableWin) | 3 (0) |
| 0x004979A0 | `??1CRenderTarget@@UAE@XZ` | place in another object | INLINE: Ego_d: progress_debug_display.obj; FableWin: progress_debug_display.obj; place 009faf70 in lib_texture.obj (FableWin) | 4 (0) |
| 0x004C3090 | `??0CEnginePrimitiveLine@@QAE@_KABVC3DVector@@1ABVCRGBColour@@MW4EEngin` | place in another object | INLINE: Ego_r: tc_graphic_appearance.obj; FableWin: tc_graphic_appearance.obj; place 006992a0 in game_camera_manager.obj (Ego_r) | 6 (3) |
| 0x004C3120 | `??0CEnginePrimitiveText@@QAE@_KABVC3DVector@@MABVCWideString@@ABVCFont` | only object has nothing to do with the class (main) | LOOK: Ego_r: tc_graphic_appearance.obj; FableWin: tc_graphic_appearance.obj | 1 (1) |
| 0x004D6C66 | `??0CRegisteredTCInfo@CTCBase@@QAE@ABV01@@Z` | compiler-generated in both PDBs (main) | LOOK: Ego_r: tc_register.obj; FableWin: tc_register.obj | 1 (1) |
| 0x004D78C5 | `??4CRegisteredTCInfo@CTCBase@@QAEAAV01@ABV01@@Z` | compiler-generated in both PDBs (main) | LOOK: Ego_r: tc_register.obj; FableWin: tc_register.obj | 1 (1) |
| 0x004EB864 | `??0CMultiStaticMeshEntryDef@@QAE@ABV0@@Z` | compiler-generated in both PDBs (main) | LOOK: Ego_r: tc_register.obj; FableWin: tc_register.obj | 1 (1) |
| 0x004EDC9B | `??0CPrizeScoreDef@@QAE@ABV0@@Z` | compiler-generated in both PDBs (main) | LOOK: Ego_r: tc_register.obj; FableWin: tc_register.obj | 1 (1) |
| 0x005110B0 | `??0CMapInfo@@QAE@ABV0@@Z` | compiler-generated in both PDBs (main) | LOOK: Ego_r: world_map.obj; FableWin: world_map.obj | 1 (1) |
| 0x00535CD0 | `?ContainsPoint@C2DBoxF@@QBE_NABVC2DVector@@@Z` | only object has nothing to do with the class (main) | LOOK: Ego_d: thing_search_filters.obj; Ego_r: thing_search_filters.obj; FableWin: thing_search_filters.obj | 1 (1) |
| 0x005485B0 | `?IsCameraYZInverted@CUserProfileManager@@QBE_NXZ` | only object has nothing to do with the class (main) | OWN OBJECT ONLY: Ego_d: ui_frontend_manager.obj; FableWin: ui_frontend_manager.obj | 1 (0) |
| 0x00548610 | `?IsHUDTooltipEnabled@CUserProfileManager@@QBE_NXZ` | only object has nothing to do with the class (main) | OWN OBJECT ONLY: FableWin: player_gui_draw_modules.obj | 5 (0) |
| 0x005812AE | `?SetActionSpeedMultiplier@CTCHaste@@QAEXPAXM@Z` | place in another object | INLINE: Ego_d: creature_action_base.obj; Ego_r: creature_action_base.obj; FableWin: creature_action_base.obj; place 006a02b0 in creature_action_use.obj (Ego_r) | 6 (0) |
| 0x005B12F4 | `??0?$pair@VCWideString@@J@std@@QAE@ABU01@@Z` | template member; pick-any by the compiler's own rule | NONE: no build has the name | 3 (3) |
| 0x005B33F4 | `??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z` | place in another object | INLINE: FableWin: thing_creature_base.obj; place 0070b4d0 in tc_animation_complex.obj (FableWin) | 12 (1) |
| 0x005BB9FA | `??0CEngineTextureMorph@@QAE@ABV0@@Z` | place in another object | INLINE: FableWin: tc_hero_attachable_appearance_modifiers.obj; place 006ca8c0 in tc_appearance_base.obj (FableWin) | 7 (0) |
| 0x0063EF50 | `??RCThingFilter_OverlappingCircle@@QBE_NABVCThing@@@Z` | place in another object | INLINE: Ego_r: thing_creature_base.obj; FableWin: thing_creature_base.obj; place 007512e0 in tc_explosion.obj (Ego_r) | 4 (2) |
| 0x00642000 | `??0CEnginePrimitiveLight@@QAE@_KABVC3DVector@@ABVCRGBColour@@MMW4EEngi` | only object has nothing to do with the class (main) | LOOK: Ego_d: tc_light.obj; FableWin: tc_light.obj | 2 (0) |
| 0x0073E8F0 | `??0CAnimFilterOfGroup@@QAE@ABVCCharString@@@Z` | place in another object | INLINE: Ego_d: creature_action.obj; FableWin: creature_action.obj; place 0073ec70 in tc_creature_mode_manager.obj (FableWin) | 81 (7) |
| 0x007D10C0 | `??0CPrizeScoreDef@@QAE@XZ` | compiler-generated in both PDBs (main) | OWN OBJECT ONLY: FableWin: tc_register.obj | 2 (0) |
| 0x007D7A00 | `??0CCardDef@@QAE@XZ` | compiler-generated in both PDBs (main) | LOOK: FableWin: tc_register.obj | 1 (0) |

The places were found with the compiler: the landed object at the place does not call the home, nor does Fable.exe there, but the same source compiled with `/Ob0` reaches the home from its own function.

## 2. Evidence

- **Own functions.** All 39: bytes and relocations equal to HEAD's object; only the COMDAT selection changes (NODUPLICATES to ANY). Strict leaf 39 of 39.
- **Identical copies.** Step 6b finds 486 copies of the 39 names in 446 landed objects outside the kit: 277 are identical to the home.
- **Differing copies: 209.** Each is in its object at HEAD under this name, and the kit changes none of those objects. DIFFCOPY_OK.txt names each one. All behave the same as the home:
  - 195 by RS4: every block of code in both functions ran in the comparison, or home and copy are the same source text under other flags or pragmas. No copy with a block that never ran, and no tree or container function, is among them.
  - 14 are not in RS4's list. Their bytes and references equal a copy that is.
- **41 of them are used** by the code of their object. They are in DIFFCOPY_REF.tsv for your review, under the owner's decision of 2026-12-23 (harmless copies may stay). Without that file step 6b stops the kit.

## 3. Checks

- Behaviour tests: 39 rows, 0 not PASS. No test was changed.
- Pre-check: KIT_E2_HOME_1_PRECHECK_PASS, 0 moves.
- New-self scan: 0 clashes (with DIFFCOPY_REF.tsv). Call targets: 56 references, 0 bad. Pick-any copies (gate step 5, with the enlarged home list): 0 gained that differ. Orphaned names: 0.
- Class tables: 8 objects; 1 reads OK, 7 have the same verdict as HEAD's object, 0 refused.

## 4. Not done, and left open

- The full gate, a whole link and `ship.sh` dry were not run by me.
- **Link order.** The owner's decision asks that the landed row stands first for each name. I did not check that.
- I did not try to remove the differing copies from the other objects.
- 0x00487520 `CPlayer::IsMainPlayer` is not in the kit. With all places read, 0x0087C580 stands in player_global_event.obj while the home comes from player.obj, so it qualifies once it is on the MAY list.
- 0x005EDF08 0x00661640 0x006622A0 0x006815F0 0x006CEC80: all places stand in the home's own object. 0x00686830: its places are the class's own deleting destructor and give no verdict. They stay strong, as do 0x006A7150 0x006A7270 0x0065EDBA 0x0065F116.
- The other rows of the two RS4 groups have a copy that is not shown to behave the same; they wait for that.

## Landing
- Queue subject: `land: 39 inline functions become pick-any homes (E2_HOME_1)`
- Body: `Name-risk work, list RS4 groups HOME and HOME_SAME. The functions were inline in retail, shown by the PDBs' object files, or written by the compiler, but their landed rows defined them strongly beside the copies in other objects. Own functions are unchanged. 209 copies with other bytes and the same behaviour stay in other landed objects.`
