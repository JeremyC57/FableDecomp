import re,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; rt=subprocess.run(['python3',L+'tools/mkrt.py','C_R3PLAIN_4'],capture_output=True,text=True).stdout
n=len(open(L+'in/C_R3PLAIN_4/rows.txt').read().split()); H=rt.count('own name unchanged')
hd=[('0065602F, 0x00656239, 0x006567EC','engine/NPlayerGui_CStatBar.h, stlport/fable_containers.h'),('00680DC0, 0x006813A0','engine/CVectorMap.h (`CKeyPairCompareLess`), stlport/fable_containers.h'),('006FCE50, 0x006FD380','engine/NAnimationEvents_CEvent.h, engine/CSmallVector.h, engine/CVectorMap.h'),('007597C0','engine/CWoundMorphs.h, engine/CVectorMap.h'),('00ADC830, 0x00ADC950','engine/CVertexGroupBlock.h, stlport/fable_containers.h'),('00B44170','stlport/fable_containers.h'),('00B6CA10','engine/CEngineLandscapeRenderer.h'),('00BBD580','engine/CEngineInternalPrimitiveParticleGroup.h'),('00BDC150','engine/CLandscapeBackgroundTreeNode.h'),('00CBA190, 0x00CBA1F0, 0x00CBAC70, 0x00CBB4D0, 0x00CBD310','engine/CCountedPointer.h')]
t=f'''# C_R3PLAIN_4: {n} landed rows take the names of the PDBs and of STLport

Account C kit (builder CB4), built from the edits of reader R3 (sheet R3_PLAIN_4). Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** The rows had stand-in names, or named their callees in a way of their own (`CMovieImpPointer`, `CRetailVector`, `SortEntries`). Callers and homes used different names for one address, so a link left the reference open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Rows that go from a class of their own to the shared header**, with switches that exist already:

| Rows | Shared header |
|---|---|
'''+''.join(f'| 0x{a} | {b} |\n' for a,b in hd)+'''
2. **0x00686240 and 0x00686200 serialise `COpinionTransientOffset`, not `CAppearanceModifierGraphics::CEntry`.** The class table 0x0125BAB0 of the only caller 0x00686200 is `CPersistContext_TransferableComponent<COpinionTransientOffset>` (RTTI). The members take the names of Ego_r.pdb. The PDBs pass references, not pointers.

3. **0x00AED290 and 0x00AEB000** are `GetParticleStats` of `NParticleEngine::CParticleEmitter` and `CParticleEmitterManager`, with a `CParticleStats&` (Ego_r.pdb and FableWin.pdb). The callee 0x00AF43B0 of 0x00AED290 takes the same form.

4. **0x00B25D00 `CEngine::OnPostDeviceReset`** called a free function `B_DoReset`. It calls the private member `SmartRestoreComponentVideoMemory` 0x00B24500 on the whole object now; two base classes give the 12-byte step from `this`.

5. **0x00C9CB60** is `LACING_ADJUST` of libvorbis 1.0.1, `lib/bitrate.c` (a static function in C; its eight callers are functions of that file). The name at HEAD was `Math_ComputeByteChunkCount`.

6. **0x01224C40** initialises `g_pszIndicatior` from `g_aszIndicator[0]` (DirectX SDK, DXUT `ImeUi.cpp`; the spelling is the SDK's). The landed rows 0x00CB2F80 and 0x00CB37A0 have the same names.

7. **0x00D37530 and 0x00E7E640** call `~CCountedPointer<CScriptGameResourceObjectMovieBase>` 0x006E7AB0 by its name, in place of a local class. `#pragma inline_depth(0)` stands around this one call, because retail calls the function here and does not expand it.

8. **A data name.** 0x00A44DF0 names the empty string 0x0129AAF4 `CCharString::NullChar`, protected as in Ego_d.pdb.

9. **0x00ADC830 and 0x00ADC950** have the same body. The order of the two in one object decides: the lower one is `~_List_base`, the higher one `~list`, as in 0x00442330 and 0x00443290.

10. **0x006A92B0 changes from a strong definition to a pick-any copy** (`HOME_CHANGE.tsv`). It is the constructor of `CJoystick::CInitRumble`; the name at HEAD was `CRecord_006a92b0`. Retail has it inline: Ego_r.pdb and FableWin.pdb take it from `thing_player_creature.obj`, while the other `CJoystick` functions come from `lib_joystick.obj`, and Fable.exe has it expanded at 0x007A8681 and 0x007B0F32. The source uses the body in engine/CJoystick.h (switch `FABLE_RETAIL_CJOYSTICK_INITRUMBLE_BODY_PASS26`). Copies in other units: OUTSIDE.

'''+f'**Rows ({n})**\n\n'+rt+f'''
A name with "no PDB" is a function of STLport 4.6 or of libvorbis. The PDB builds use another STL, so the PDBs cannot list it. `DESCRIPTIVE.tsv` gives for each the element type and the caller that proves it.

**Own functions.** All {n} rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Not in this kit.** Other landed units still name 0x0129AAF4, 0x006E7AB0, 0x00432EE9 and 0x0075C040 in ways of their own, as at HEAD.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: {n} rows take the PDB and STLport names of their functions (C_R3PLAIN_4)`
- Body: `Sort helpers, list and vector members, particle, engine and script functions had stand-in names, and callers used other names than the homes. They take the names of Ego_r.pdb and FableWin.pdb, or the STLport 4.6 name where the PDBs have no instance. One function is LACING_ADJUST of libvorbis. No shared header changes.`
'''
open(L+'r/k4.draft.md','w').write(t)
