BASE='NSCRIPT CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE CLEVELSCRIPTBASE CENTITYSCRIPTBASE_ORIGINAL_MEMBERS BASE_OBJECT CCHARSTRING CDEFSTRINGTABLE DEF_CLASS_BASE STLP_MAP STLP_MAP_CTOR_NOINLINE STLP_TREE_MERASE_DECL_ONLY STLP_TREE_DTOR_DECL_ONLY STLP_MAP_DTOR_DECL_ONLY STLP_MAP_INDEX_DECL_ONLY CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR SCOPED_MOVIE_PASS33 CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR '
I1='fable_string.h engine/CCountedPointer.h engine/CScriptThing.h stlport/fable_map.h engine/CScriptGameResourceObjectScriptedThingBase.h engine/CEntityScriptBase.h '
I2=' engine/CGameScriptInterfaceBase.h engine/CScriptGameResourceObjectMovieBase.h engine/CWideScreenMagicPauseEntities.h engine/fable_script_cutscene.h engine/TRetVoid.h'
SRC='''//   (CCharString 0x0099EBF0 / 0x0099EAE0 and the cast map's ctor 0x00CDBF70, ~map 0x00CDBFB0, operator[] 0x00CD3D2E are other rows, called.)
'''
HD={
'00ce15e0':('''
// NScript::CPersonalScript_GlobalThingsScript::CTargetForKey::Main() -- the Minion Camp silver-key target: set an alive predicate over Me; once the target is done or the Minion Camp quest is active, remove Me (the later code still runs); otherwise wait until Me is hit, then make the silver key at "GenerateKeyHere", play CS_STANDING_STONE with the hero inside a paused movie sequence, make the end-game focal site persistent and give it the "nothing stuck" click text, mark the target done and remove Me
// Inline-budget: /Og- with `#pragma optimize("g",on)` and /d2vol8 select VC7.1's budget inliner (docs/pipeline/GOTCHAS.md, 0x00D17A80), which leaves the movie handle's counted release 0x006E7AB0 called in the expanded ~CScriptGameResourceObjectMovieBase, as in the landed 0x00D0FE80; its unused movie copies are retail's
// Leaf: ?Main@CTargetForKey@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE15E0, 954 bytes, plain `ret`; entity-script vtable 0x012C3418 slot 1.
// Callees: CIsThingAlive (vtable 0x012C32F0) over CScriptThing copy 0x004ABE90 / ~CScriptThing 0x004AA840, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CBaseObject 0x0099A380 / operator= 0x0099A3B0 / ~ 0x0099A430,
//   CCountedPointer<ScriptedThingBase>::operator= 0x008AB1E0, ~ScriptedThingBase 0x007E74D0, the cast map 0x00CDBF70 / 0x00CDBFB0 / 0x00CD3D2E,
//   the movie handle's counted release 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D; CScriptThing slots 21 MsgIsHitBy and 4 SetDataString (expanded, as
//   the home 0x004AA930 has it); CGameScriptInterfaceBase slots 7, 8, 70, 72, 77, 99, 108, 284, 370, 376, 379, 477.
// Layout: Ego_r.pdb CTargetForKey, 0x20 bytes: ParentClass +0x14, PMasterData +0x18, TargetForKeyDone +0x1c.
// Locals: FableWin.pdb (PutKeyHere, seh_hero, mymap, speech_movie, PauseMyEntitiesPlease, Stone, _Fail_Val); the one-member SpeechMovie scope is
//   inferred from the cleanup order, as in 0x00D0FE80 (the PDB has the plain local speech_movie).
''',BASE+'CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN CCOUNTEDPOINTER_ASSIGN_DECL_ONLY EMPTY_SCRIPT_ALIVE_CTOR_PASS31',
 I1+'engine/CPersonalScript_GlobalThingsScript.h engine/CIsThingAlive.h'+I2,'''// Expanded at this row's one site, text of the home 0x004AA930.
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline void CScriptThing::SetDataString(const CCharString& data) { if (!PImp.IsNull()) PImp->SetDataString(data); }
'''),
'00df4be0':('''
// NScript::CQ_TentacleKrakenBossFightScript::CTheKraken::Main() -- the kraken boss entity script: set a conscious predicate over Me, run a frame, wait until the kraken's health reaches zero, then take the hero under scripted control and play CS_KRAKEN_OUTRO in a paused movie sequence, and idle until the script is done
// Inline-budget: /Og- with `#pragma optimize("g",on)` and /d2vol8 select VC7.1's budget inliner (docs/pipeline/GOTCHAS.md, 0x00D17A80), which leaves the movie handle's counted release 0x006E7AB0 called in the expanded ~CScriptGameResourceObjectMovieBase, as in the landed 0x00D0FE80; its unused movie copies are retail's; `#pragma inline_depth(0)` around the two cancellation returns of the health wait keeps ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 called there
// Leaf: ?Main@CTheKraken@CQ_TentacleKrakenBossFightScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DF4BE0, 531 bytes; entity-script vtable 0x012DE5AC slot 1 (Alloc 0x00DF4730).
// Callees: CIsThingConscious (vtable 0x012C2FE8) over CScriptThing copy 0x004ABE90 / ~CScriptThing 0x004AA840, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseObject 0x0099A380 / ~ 0x0099A430, ScriptedThingBase operator= 0x008ABD10 / ~ 0x007E74D0, the cast
//   map 0x00CDBF70 / 0x00CDBFB0 / 0x00CD3D2E, the movie handle's counted release 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D, CCharString 0x0099EBF0 /
//   ~ 0x0099EAE0; CGameScriptInterfaceBase slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 264 GetHealth, 370 StartMovieSequence, 379
//   PauseAllNonScriptedEntities.
// Layout: Ego_r.pdb CTheKraken, 0x1c bytes: ParentClass +0x14, PMasterData +0x18.
// Locals: FableWin.pdb (seh_me, built and never used; seh_Hero, mymap, speech_movie, PauseMyEntitiesPlease, _Fail_Val); the one-member SpeechMovie
//   scope is inferred from the cleanup order, as in 0x00D0FE80 (the PDB has the plain local speech_movie).
''',BASE+'CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_CTHEKRAKEN',
 I1+'engine/CQ_TentacleKrakenBossFightScript.h engine/CIsThingConscious.h'+I2,'''inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
'''),
}
