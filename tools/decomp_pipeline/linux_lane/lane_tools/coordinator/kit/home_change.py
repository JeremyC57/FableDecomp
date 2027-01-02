#!/usr/bin/env python3
"""home_change.py --report <kit> <measure.tsv> : prints every row whose own COMDAT selection changes, stated or not (measure.tsv: all rows of the kit).
It stops (exit 1) when a pick-any function becomes strong and the kit file TO_STRONG.tsv (address, reason) has no line for it, or when that file is
wrong (account C, 2026-12-26: 0x00457F73 landed as strong by mistake in C_DEFTAB_3F, and only a printed line said so). It stops as well when a strong
function becomes pick-any and HOME_CHANGE.tsv has no line for it (account C, 2026-12-27: without the file nothing asked; 23 rows had landed so; the
proof of two, 0x0061A8A0 and 0x00B7C510, is still open). No line is needed for what is pick-any by itself (kind(): templates and deleting destructors), for the compiler's start-up and exit
pieces (_$E<n>) and for the rows of EH funclets, which follow their parent's form.
home_change.py <kit> <measure.tsv> <STRONGDEF.txt> : the kit file HOME_CHANGE.tsv (address, from, to, rule), one line per row whose own COMDAT selection
changes on purpose from NODUPLICATES (a strong home) to ANY (pick-any), with the rule that allows it.
The file only states a change; for now it may hold these rows and nothing else: the five reverb rows (EXTRA_RULES 2026-12-22: the owner lets these five
land in the compiler-generated form, and such a function is pick-any), the four libpk item destructors (EXTRA_RULES 2026-12-23: the same answer for
these four) and nine more of them (EXTRA_RULES 2026-12-23), and 0x00C09B70 ~CItemList of kit GEN_CTR_1 and 0x00C17AD0 of kit NE3_MORPHABLE_1 (EXTRA_RULES "Inline-dtor header opt-in +
DEFDTOR harness home: confirmed": a user-written destructor, inline in the shared header, all copies equal).
land_check runs this before step 7d. measure.tsv: address, HEAD object, new object, head leaf, new leaf, for the rows of the file. It stops when a
line is malformed, names a row that is not in the kit's rows.txt, does not fit the selections measured in the two objects, or when the
strong-definition check has a CLASH line for the row. leafeq_eh.py reads the same lines for the parent of an EH funclet row (accept)."""
import os, re, sys
sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
FILE = 'HOME_CHANGE.tsv'
STRONG = 'TO_STRONG.tsv'
FUNCLETS = '0120f000'   # Fable.exe's EH funclets, start-up and exit functions stand from here on, as in calltargets.py
MAY = ('00c69870', '00c69880', '00c698d0', '00c6a280', '00c75530',   # EXTRA_RULES 2026-12-22, five reverb rows
       '00c1f540', '00c1fea0', '00c1fef0', '00c202f0',   # EXTRA_RULES 2026-12-23, four libpk item destructors
       '00c1ff20', '00c1ff90', '00c20000', '00c1f550', '00c1f5a0', '00c1f5f0', '00c200d0', '00c20150', '00c201d0',   # EXTRA_RULES 2026-12-23, nine more of them
       '00c3efa0', '00c3f030', '00c3f660', '00c3f680', '00c3f7b0', '00c3f7f0',   # EXTRA_RULES 2026-12-25, six sound mixer functions
       '00c09b70',   # ~CItemList, inline-dtor header opt-in with a harness home (kit GEN_CTR_1)
       '00c09f30', '00c0a610', '00c0a5c0',   # the destructor and the two constructors of the two item lists, the same rule (kit NE3_ITEM_LISTS_1): retail has them inline in 0x00C0A6D0, 0x00C10400, 0x00C104F0
       # account B, 2026-12-23: inline functions of shared headers; the code at the named places in Fable.exe was read (inline_places.py)
       '006689e0', '006b62b0', '004a8f50',   # kit B_UIQUEST_1
       '00a0bd00', '009ea2b0', '009ea2e0',   # kits B_EVENTVEC_QUEST_1, B_SOUNDBANK_1, B_CONSTRUCT_2
       '007f9f00',   # kit B_TARGETSORT_1
       '00abc890', '00abc7b0',   # kit B_CHUNKEDFILE_1
       '0042bec0', '009c5be0', '009f0080', '009f00f0',   # destructors that both PDBs flag as compiler-generated (EXTRA_RULES 2026-12-19, four conditions): no inline place needed
       '00401490', '0042dae0', '0041c830', '009fc5c0', '009e2540',   # kits B_CALLERNAMES_4, B_CALLERNAMES_10, B_SHARED_1
       '0073cf70', '0078df30', '007936c0', '00513bf0',   # flagged as compiler-generated in both PDBs: ~CIcicleData, two ~PerCreatureInfo (kit B_BANKTREES_1), CMapInfo::operator= (B_CALLERNAMES_6)
       '007f9660', '007f9e70', '007f9480', '00789238',   # inline by the PDBs' object files (EXTRA_RULES, same section): the targeting comparators (kit B_TARGETSORT_1) and a CHitParameters constructor (B_SHAPES_1)
       # account A, editor ED2, 2026-12-23 (obj_homes.py): inline because a place stands in another object than the home, or two builds took the home from two objects
       '004159b0', '004159e0', '00415bf0', '00419220', '0041c930', '00429880', '00429e29', '0042be50',
       '00434840', '004348d0', '00436560', '0044c32d', '0047cfee', '00485cf1', '0048db13', '0048db35',
       '004979a0', '004c3090', '005812ae', '005b33f4', '005bb9fa', '0063ef50', '0073e8f0',
       # ... because the only object that supplies them has nothing to do with their class
       '0041c850', '004c3120', '00535cd0', '005485b0', '00548610', '00642000',
       # ... written by the compiler (COMPGEN in both PDBs): never strong in retail
       '0046f6af', '0046f6dc', '004d6c66', '004d78c5', '004eb864', '004edc9b', '005110b0', '007d10c0', '007d7a00',
       '00b564e0',   # ~CIndexBuffer, inline at 0x00B621A0 (engine_sky_renderer.obj; home in engine_landscape.obj; account C)
       '00487520',   # CPlayer::IsMainPlayer, inline at 0x0087C580 (player_global_event.obj; home in player.obj; editor ED2)
       '00987e50',   # CPixelShader::operator=, inline at 0x00B8B630 (engine_billboard_generator.obj; home in engine_landscape.obj; account C)
       # account B, 2026-12-23: compiler-generated destructors and one copy constructor (both PDBs' class records, no class table stored) ...
       '00a5eb70', '00a98640', '00a986d0', '00419352', '00419764', '00455e59', '0047955b', '007d9ef0', '0049d380',
       '00401400',   # ... ??_I, the compiler's own vector destructor iterator
       '00a0be10', '0084b010',   # account B: CRightHandedSet::Normalise, inline at 0x00A0C570; CEventExpressionPerformedTo's constructor (every member of the class comes from objects that are not its own: creature_action, tc_guard, game_script_thing, ...)
       '00a32960',   # C3DMeshVolume::operator=, compiler-generated in both PDBs (account C)
       '00742fd0', '00743000', '0073a5d0',   # ~CModeDragonFlyingBase, ~CModeDragonFlying, ~CModeDragonBase: compiler-generated in both PDBs, no table of their own stored (editor ED2)
       '0041c090', '0041c150', '0041c700',   # CGraphicFrameData::Release, CGraphicFrame::UnInitialise: expanded in place at 00a69f70 and 00b2d330 (account B)
       '0048bc40',   # CThing::IsIncludedInThingScans: both PDBs take it from global_console.obj, not thing.obj (account B)
       '00471a09',   # CAnimationEntry::operator=: compiler-generated in both PDBs, body written out behind an opt-in (account B)
       '00415c10',   # CAFile::CAFile(): two PDBs take it from main_game_component.obj, the class's own functions stand in lib_file_abstract.obj (account B)
       '00a98710', '00a98680',   # CVertexShaderInputStatic / InputAnimated(unsigned long, bool): expanded in place at 00a91390 / 00a90fc0 (account B)
       '007f9730',   # copy constructor of CThingCompare_BestForTargeting2: compiler-generated in both PDBs, supplied by two different objects (account B)
       '006691c0',   # CThingCreatureBase::ClearAttackedByCreature: expanded in place at 006ac140, an object of another class (account B)
       '00414e30',   # CStringParser(const char*, ...): expanded in place at six addresses; both PDBs take it from command_line.obj (account B)
       # account A, editor ED2, 2026-12-23, kits E2_HOME_2 to _4: compiler-generated in Ego_r.pdb and FableWin.pdb (constructors, copies, assignments, destructors; each name read against both type streams twice, by the editor and by the coordinator)
       '004131a0', '004131d0', '00415e50', '0042f7c1', '00431be0', '00433f90', '004340d0', '00434240', '00436d30', '0043e3d0', '00441380', '00447bb0',
       '0044c146', '0044c301', '0044c317', '0044c368', '0044c37e', '0044c394', '0044c3d8', '0044c5bd', '0044c5d3', '0044c5e9', '0044c5ff', '0044c615',
       '0044c62b', '0044c641', '0044c657', '0044c66d', '0044c683', '0044c699', '0044f607', '00454eff', '00455572', '004556b8', '0045654c', '00456802',
       '0045686d', '00456de3', '004579f7', '00457efd', '00457f73', '004588fb', '00458c87', '0045933d', '00459537', '0045956c', '004595ff', '004596ee',
       '0045974e', '00459783', '0046a130', '0046f1b4', '00473046', '0047318d', '004784b3', '0047bde0', '004935f8', '004b73a0', '004c4160', '004d324b',
       '004d3291', '004d330a', '004d33b0', '004d33c6', '004d340c', '004d3452', '004d35cc', '004d3642', '004d3826', '004d38b7', '004d3926', '004d3dc9',
       '004d40fe', '004d4144', '004d4199', '004d4578', '004d462a', '004d46e3', '004d488b', '004d4b85', '004d4e66', '004d4ffd', '004d50a0', '004d5116',
       '004d512c', '004d51ff', '004d52e8', '004d5392', '004d583d', '004d5969', '004d597f', '004d59c8', '004d5b03', '004d5c31', '004d5c77', '004d5cbd',
       '004d5d83', '004d5dac', '004d5dd5', '004d5dfe', '004d5f95', '004d6165', '004d618e', '004d6239', '004d648d', '004d64e6', '004d65ef', '004d665e',
       '004d669a', '004d79f9', '004d7a0f', '004d7a4a', '004d7a60', '004d7ad3', '004e25f1', '004e382c', '004e38ce', '004e3939', '004e398c', '004e39ce',
       '004e3aca', '004e3b6c', '004e3c0e', '004e3f65', '0050b420', '0050b490', '0050f910', '00517850', '005195b0', '0051a110', '00528200', '00579c35',
       '00675b10', '00687270', '006b0e00', '006e4900', '006e6b60', '006e7150', '006f46d0', '006f4850', '006f4990', '0070b930', '00710b80', '00711d50',
       '0078e300', '00792830', '00793940', '007d10f0', '008126b0', '0082c370', '00850330', '008f0080', '008fd255', '008fd3f8', '008fd459', '008fd50d',
       '008fd532', '008fd5ce', '008fd6e8', '008fd70d', '008fd732', '008fd757', '008fd7a2', '008fd7c7', '008fd880', '008fd98c', '008fd9da', '008fdc7c',
       '008fdde3', '008fde1b', '008fde40', '008fe0cd', '008fe191', '008fe227', '008fe272', '008fe29b', '008fe4c3', '008fe593', '008fe5b8', '008fe697',
       '008fe6bc', '008fe6e1', '008fe706', '008fe72b', '008fe750', '008fe818', '008fe83d', '008fe8a6', '008fe940', '008fec6b', '008feddb', '008fef8b',
       '008ff247', '008ff2bb', '008ff2ec', '008ff35a', '008ff720', '008ff94e', '008ff98e', '008ff9c0', '00900008', '0090004b', '0090035d', '009003a0',
       '00900720', '00900b41', '00900b81', '00901178', '009011b8', '009013fa', '009019aa', '009019ea', '00902122', '009021c8', '0090233c', '009025ee',
       '00902b74', '00902c55', '009439d0',
       # ... two builds took them from different objects, or the one object is not the class's own (obj_homes.py)
       '0052ada0',   # one object, not the class's own: FableWin thing_manager.obj
       '006f5610',   # one object, not the class's own: FableWin creature_action_register.obj
       '006f5650',   # one object, not the class's own: FableWin creature_action_register.obj
       '006f5ac0',   # one object, not the class's own: FableWin creature_action_register.obj
       '00485400',   # one object, not the class's own: tc_in_game_menu.obj (Ego_r, FableWin)
       '00434870',   # two builds took it from different objects: subtitle_renderer.obj (Ego_d, FableWin), display_engine.obj (Ego_r)
       '0041c800',   # static function of STLport's tree node, inline in _tree.h
       '006a06e0',   # two builds took it from different objects: Ego_d: tcd_particle_emitter.obj; Ego_r: creature_action.obj; FableWin: tcd_particle_emitter.obj
       '007beb10',   # CEventShotStruck::GetType: in both PDBs only in its user's object tc_shot_definition_base.obj, in FableWin.pdb (39) between the constructor 38 and the deleting destructor 41 (the two other objects of Ego_r.pdb named here before were folded functions of other classes)
       '00bbbdb0',   # CEngineSubPrimitiveParticleGroup's constructor: expanded at 00be0d0f, in another object (engine_primitive_manager_2d_particle_group.obj), and at 00bbbfa0 (account B)
       '00bd92e0', '00bd9940', '00bd9830', '00bd94e0', '00bd9710',   # constructors of the internal animated mesh primitives: nothing in Fable.exe refers to them, both factories (00bd6df0, 00bd6b90) have them expanded; as plain functions they need an inline flag that spoils 31 other copies of the objects (table in the log, 2026-12-23; account C, C_IPRIM_3)
       '00af8d50',   # GFPackFloat: expanded at 00b103f0 and 00b13530, in another object (psc_emitter_generic.obj); nothing in Fable.exe calls it (account C, C_PSC_1)
       '004c20d0', '004c2110', '004c2dd0', '004c2e20',   # constructors of the position, orientation, blend state and animation interpolators: expanded at 00bd92e0, in another object than the home (account C, C_IPRIM_3)
       '0041bdb0',   # ~CGraphicFrameData: expanded at 009fe72b in 009fe6c0, lib_graphic_data_bank.obj, home in ui_sprite.obj (account C, C_RES_1)
       '00abef60',   # C3DMeshMaterial::CFilenames::CFilenames(): compiler-generated in both PDBs (account C, C_RES_1)
       '00cd2ae2', '00f37970', '00cdbc50',   # B_FILLN_1: compiler-generated in both PDBs (COMPGEN in the class records), read by A: two copy constructors that copy member by member, one destructor (CScreenFilterSThingByPass, CGPUScratchBufferTextureManager::CResourceEntry, CQ_AmbushTradersScript::TeleportData)
       '009a0b00',   # ~CFontBank: expanded at 00ab7aec in 00ab7a70 (~CStaticFontBank, lib_font_bank.obj), home in lib_streaming_font_bank.obj (account C, C_STRINGS_2)
       '009eea10',   # CConsoleCommandLine(const CCharString&) (C_CONSOLE_1): inline at 0x009EB260; behind its first user in FableWin, among the template instances in Ego_r and in Fable.exe
       '00b8b5e0',   # CEnginePrimitiveRenderUtil() (C_BILLBOARD_1): expanded in another object, CEngineClothRenderer's constructor 0x00BB5040 (engine_primitive_manager_cloth.obj), and at 0x00B8B630
       '00b80660',   # CParticleContext() (C_CLOTHSIM_1): compiler-generated in Ego_r and FableWin; expanded in 0x00B80900 and 0x00B81AD0, whose own table store overwrites its store
       '009cb910',   # CBankCreatorException(const CCharString&) (C_STRINGS_4): lib_bank_file.obj in Ego_d, lib_text_bank.obj in FableWin; expanded at 0x009CE630 (thrown there)
       '009a07a0', '009a07f0',   # CCharStringData(long, char) and (const char*, long) (C_STRINGS_2): expanded at 0x0099EB40, 0x0099F2E0 and 0x0099EA60; 82nd and 83rd in lib_char_string.obj (FableWin), behind their users and the file's last ordinary function (66th), among the inline members
       '004a8fb0', '004af240', '004b65c0', '004fad50',   # C_STRINGS_3: ~CAtmosCopyInfo, ~CQuestManager::CQuestCard, ~CRuntimeQuestPersistence::CPersistInfo, ~CThingAICreatureInit:
       '00525df0', '00564890', '006f8fc0', '00754b90',   # ~CThingTypeInit, ~CTCHeroOnlineScoreboard::CClanMember, ~CSymbolMap::CSymbolInfo, ~CEnginePrimitiveAttachmentInfo; compiler-generated in Ego_r and FableWin
       '00bd91c0', '00bd9200',   # CEngineInternalPrimitiveAnimatedMesh::CCache() and ~CCache (C_LAST_1): compiler-generated in Ego_r and FableWin; the constructor's body stays written out
       '00a9d330',   # ~CMirroredTextureHighlightsChunk (C_CHUNKEDFILE_1): FableWin and Ego_d take it from lib_3d_mesh_file.obj, not from the class's own object; expanded at 0x00A9BBE0 with its table store
       '00cdb360', '00cdb3c0',   # CQ_OrchardFarmRaidScript::CCrateTeamManager (C_CRATETEAM_1): the constructor is expanded whole at 0x00DCC0C0 in 0x00DCC040, nothing calls it; ~ is compiler-generated in Ego_r and FableWin
       '0041be50', '0041c4a0',   # CEnginePrimitiveHandle() and ~CEnginePrimitiveHandle (C_PRIMHOMES_1): FableWin takes them from subtitle_renderer.obj and global_console.obj, two users; inline in 57 and 54 rows of Fable.exe, no reference to either address
       '006558ce',   # CEnginePrimitiveSprite(..., EEnginePrimitiveBlendMode, ...) (asked by C): both PDBs take it from thing_creature_base.obj, a user; it stands among that object's pick-any std:: copies (00655884) and 0065595c
       '0077bd70',   # CEnginePrimitiveStaticMesh(...) (asked by C): both PDBs take it from tc_graphic_appearance_static_mesh.obj, a user; it stands between that object's own functions 0077bd20 and 0077be30
       '0066c2f0', '006ca760', '007b2720', '009005ec', '0090190f', '00903456',   # ~CTCSoundPlayer, ~CTCHero, ~CTCFishing, ~CAIStateGroup_NymphFloatAround, _Thunder, _ScorpionKing (E1_CTORDTOR_1): compiler-generated in Ego_r and FableWin; members, then a jump to the base's destructor (0x00686830 / 0x008FD288), no class table stored
       '004ad960',   # ~CBulletTimeManager (E1_THIN_3): compiler-generated in Ego_r and FableWin, no class table stored
       '00550800',   # ~CIVCountedPointeeBase (E1_THIN_3): FableWin takes it from definition_manager.obj, a user; inline in 0x004C2F50 (deleting destructor of CEngineMeshEffect) and other files
       '00c0fdf0', '00c0fe90', '00c0fee0', '00c0ff30', '00c0fe40', '00c0f580', '00c0f780', '00c0f980',   # list classes of libpk, asked by C (BANK_LISTS_1): constructors inline in 00c0edf0, destructors in 00c0ece0, each with its own class table
       '00c2cfe0', '00c15900', '00c159a0', '00c15950', '00c154f0', '00c0a660', '00c0a160',   # the same (ATMOS_1 00c2cbd0; EVENT_LISTS_1 00c14e40, 00c14f90; SYSTEM_LIST_1 00c094a0, 00c09380); no constructor has a caller in Fable.exe
       '006a92b0',   # CJoystick::CInitRumble's constructor: two PDBs take it from thing_player_creature.obj, the class's own functions stand in lib_joystick.obj; expanded at 007a8681 and 007b0f32 in two other objects (asked by C)
       '0045368c', '00453698',   # CHeroAbilityStatWeight's and CHeroAbilityStatPackage's constructors, asked by C (C_MAPCTOR_1): compiler-generated in both type records, no call, jump or word goes to them; expanded in 00458aa7 (0045326d seven times, 0045324f once) and 00458c19 (0045324f)
       '00c35d10',   # CCodaBufferQueue::GetPlayBuffer, asked by C (C_CODASOURCE_2): COMDAT of the header inline in the SDK's CodaSource.obj; one call (00c5b40a), expanded at 00c43927, 00c43de7 and 00c440a2 with the size tested twice in a row
       '00c0f000',   # destructor of the sound bank's find-driver visitor, asked by C (C_BANK_CLASS_1): the visitor stands on the stack of 00c0ea70, the unwind code 01211070 jumps to it, the normal end has no call: expanded there, its dead table store dropped
       '00453e51', '004d97ce', '00710900', '008fddaa', '008fe880', '009825c0',   # six destructors, asked by C (C_NONAME_3): compiler-generated in both PDBs, no table of their own class stored (EXTRA_RULES 2026-12-19, four conditions)
       '00bcbea0', '00bcd7c0',   # destructors of the sprite-trail and weapon-trail primitive managers, asked by C (C_TREEFILER_1): compiler-generated in both PDBs, only tables of members and bases stored (EXTRA_RULES 2026-12-19, four conditions)
       '0044fa6d', '0045ce22', '004e0d7e', '004e26f1', '004e27e0', '006b14f0',
       '00719c70', '00730440', '007b5130', '007b80b0', '0084b690',   # flagged as compiler-generated in both PDBs, no store of their own class table: five defs, five components, one event (kit C_DEL1_1, account C)
       '0045645d',   # ~CSoundMap, flagged as compiler-generated in both PDBs, a class without virtual functions (kit C_DEL1_1, account C)
       '008b9150', '008c5b30', '0090a760',   # constructors of three creature actions, inline by the PDBs' object files and at 0x008B90C8, 0x008C532C, 0x008C53D5, 0x0090A58D (kit C_CTORS_1, account C)
       '0099a540',   # CFileInformation(), flagged as compiler-generated in both PDBs, a class without virtual functions; the body stays written out (kit C_CWADFILE_1, account C)
       '00b98b10',   # CEngineSubPrimitiveBoundingBox(CEngineInternalPrimitiveOcclusionBase*), inline in engine/CEngineSubPrimitiveBoundingBox.h; FableWin.pdb has it from Engine_Primitive_Manager_Animated_Meshes.obj, its first user (kit C_ENGCOMP_1, account C)
       '004c6fb0',   # NTCMessages::CMessageBase(), compiler-generated in both PDBs (Ego_r.pdb, FableWin.pdb: COMPGEN); Fable.exe has it inline in 0x0071E130 and never calls it (kit C_CTCTAB_4, account C)
       '004e1437',   # CTCKraken::~CTCKraken, compiler-generated in the PDB type records; its deleting destructor calls it (kit C_CTCTAB_5, account C)
       '004e74f8',   # CTCCarrying::~CTCCarrying, the same (kit C_CTCTAB_5, account C)
       '004da939',   # CTCActionUseBase(CThing&), inline by the PDBs' object files (tc_register.obj in both) and expanded in 0x0072A630 and 0x0072E690 (kit C_CTCTAB_5, account C)
       '006f5530',   # CCreatureAction_ScreamerDrainAttack(), inline: Ego_d.pdb has it in creature_action_register.obj, 0x006F5C10 expands it (kit C_ACTION_1, account C)
       '006f5690',   # CCombatAction_StrikeResponseMazeDoForcePush(), inline: Ego_d.pdb has it in creature_action_register.obj, 0x006F5C10 expands it (kit C_ACTION_1, account C)
       '006f5790',   # CCombatAction_StrikeResponseScorpionKing(), inline: Ego_d.pdb has it in creature_action_register.obj, 0x006F5C10 expands it (kit C_ACTION_1, account C)
       '006f5a40',   # CCreatureAction_BanditKingGetHit(), inline: Ego_d.pdb has it in creature_action_register.obj, 0x006F5C10 expands it (kit C_ACTION_1, account C)
       '006f5a70',   # CCreatureAction_HobbeSpellcasterAim(), inline: Ego_d.pdb has it in creature_action_register.obj, 0x006F5C10 expands it (kit C_ACTION_1, account C)
       '006f5b00',   # CCreatureAction_NymphGetHit(), inline: Ego_d.pdb has it in creature_action_register.obj, 0x006F5C10 expands it (kit C_ACTION_1, account C)
       '006f5b20',   # CCreatureAction_NymphGetHitDie(), inline: Ego_d.pdb has it in creature_action_register.obj, 0x006F5C10 expands it (kit C_ACTION_1, account C)
       '004e017a',   # ~CBuyableHouseDef, compiler-generated in both PDBs, tc_register.obj (kit C_DEFTAB_3F, account C)
       '004e11f8',   # ~CTavernGameSpotTheAdditionDef, compiler-generated in both PDBs, tc_register.obj (kit C_DEFTAB_3F, account C)
       '0073e9d0',   # CAnimFilterOf2Groups(const CCharString&, const CCharString&) (C_MODETAB_2): FableWin takes it from tc_creature_mode_manager.obj; inline in the constructors 0x0073FEA0, 0x009380E0 and 0x009381B0, the last two of ai_state_group_uses_seat.obj; no reference to the address in Fable.exe
       '00453ef1', '00453f18',   # operator= of CCombatAbilityMeleeAttackData and CCombatAbilityData (C_DEFTAB_3F): compiler-generated in both PDBs, 39 bytes in Ego_r's definition_manager.obj as in Fable.exe; plain member copies, called from the Copy bodies and operator= of the combat ability definitions
       '00b84030',   # ~CEngineClothSimulationAnimatedMesh (C_PRIMTAB_2): compiler-generated in both PDBs; the deleting destructor 0x00B84190 has the same body in place, that of the derived 2D class 0x00B841E0 calls it
       '00bc5420',   # ~CEnginePrimitiveManagerParticleLineGroup (C_PRIMTAB_1): compiler-generated in both PDBs; the one caller is its deleting destructor 0x00BC5400
       '00b3eb90',   # ~CEngineVSConstantLayoutRepeatedMesh (C_PRIMTAB_4): compiler-generated in both PDBs; FableWin takes it from engine_resource_manager.obj, the class's functions stand in engine_vs_layout_repeated_mesh.obj
       '004e9627',   # CObjectAugmentationParticleSet() (C_DEFTAB_3G): written by hand, inline: expanded in CWeaponDef's constructor 0x004E2612, called in 0x004E9550; FableWin has it in tc_register.obj, a file that only uses the class
       '0071b800',   # NTCMessages::CMessageOnMorphChanged() (C_CTCTAB_4): FableWin has it in tc_hero_appearance.obj behind its first user, among the class's functions made on demand; inline at 0x0071E13F, no reference to the address in Fable.exe
       '007420e0', '0084b840',   # ~CModeStrafe and ~CModeSleepBed (C_MODETAB_2): compiler-generated in both PDBs, no table of their own stored; the one caller of each is its deleting destructor
       # destructors of definition classes, compiler-generated in both PDBs, no table of their own stored, one caller each: the deleting destructor (C_DEFTAB_3F, C_DEFTAB_3G)
       '004e3cb3', '0044f81a', '004573fd', '004575fc', '00457ca0', '004d7fad', '0045641a', '004e2365', '004e3d4a',
       '0046fece', '00bb1db0',   # CAppearanceModifierGraphics() (C_DEFTAB_3G) and CParticleSimulationRenderData() (C_SHADERTAB_1): compiler-generated in both PDBs
       '00987f10',   # ~CSimpleMemoryPool (C_PRIMTAB_2): inline in the class: FableWin has it in Engine.obj, the constructor in lib_simple_memory_pool.obj; in place in 0x00987F30 and six rows of other objects, no reference to the address
       '0044c0c0',   # CSubDefClassBase() (C_DEFTAB_6): inline in the class: FableWin and Ego_r have it in definition_manager.obj; in place in the constructors 0x007D10C0 and 0x007D10F0 of derived classes
       '004cb750', '005d8c90',   # NTCMessages::CMessageClearPrimitives() and CMessageOnPickup() (C_CTCTAB_4), as 0071b800: FableWin has each behind its first user, in front of the class's functions made on demand; inline in 0x004C8CF0 and 0x005D8D50, no reference to the addresses
       '009156c0',   # NEntityEvents::CEventChildHurtGoToMother(const CThing*) (C_OTHTAB_2), as 004cb750: inline at 0x00915290, no reference in Fable.exe; there and in FableWin it stands behind the state group's functions, in front of the class's functions made on demand
       '0066a4f0', '0066a510',   # ~CCombatAction_GenericStrikeResponseBase and ~CCombatAction_GenericStrikeResponse (C_ACTION_1): compiler-generated in both PDBs, no store of a class table; FableWin has both in thing_creature_base.obj, the object of 0x00667450
       '00450bff',   # ~CGameDefinitionManager (C_OTHTAB_1): no class record in the PDBs; no store of its class table (written out it has one, 121 bytes for 115); in Ego_r, FableWin and Fable.exe it stands among the functions made on demand, away from the .cpp file's own; one caller, its ??_G
       '0096c010',   # CCreatureAction_WhisperJumpIntoSky(CThingCreatureBase&, CThing&) (C_ACTION_10): no reference in Fable.exe, inline in 0x0096AF60; it stands between the functions made on demand of the three Whisper action classes (0x0096BF60 to 0x0096C180); FableWin has it in the same place
       '008c9620',   # CCreatureAction_BanditKingUnstuck(CThingCreatureBase&) (C_ACTION_2): no reference in Fable.exe, inline in 0x008C8C30, 0x008C8F70 and 0x008C91E0; FableWin has it behind its first user, between the functions made on demand of two classes; so has Fable.exe
       '00906ac0', '00906b00', '008ae160',   # constructors of CCreatureAction_CombatIdle, _CombatBoast and _InterruptableMidAttack (C_ACTION_1): class bodies, as Fable.exe expands each in functions of three source files or more (both PDBs name the objects)
       '008e4800', '00953750', '00953530', '00907fb0', '0074dd20',   # constructors of CCreatureAction_ForcePushOutOf, _DragonFireBlastForward, _DragonHoverOutOf, _TrollWhackGroundBase (C_ACTION_6, _7): in FableWin.pdb in the object of their user, the class's own functions in another; _UndeadIdleUnderground (C_ACTION_6): used in tc_creature_generator, expanded in combat_action_undead
       '008c38b0',   # CCombatAction_WillForcePushInto(CThingCreatureBase&) (C_ACTION_6): stands in combat_action_rival_heroes, expanded at 0x009745FE in Summon of ai_state_group_jack_of_blades_stage1 (both PDBs), the one-creature form (base 0x00858030)
       '004e1722',   # CRumbleDef(), compiler-generated in both PDBs (Ego_r.pdb, FableWin.pdb: COMPGEN), called by CRumbleDef::Alloc 0x004E3290 (kit C_DEFTAB_6)
       '004663e7',   # NSpeechGainManager::CDialogueLayerDef copy constructor, compiler-generated in both PDBs (Ego_r.pdb, FableWin.pdb: COMPGEN) (kit C_DEFTAB_6)
       '00aab980',   # CASoundEmitter() (kit C_SOUNDMGR_1): interface class without a PDB record or a file of its own; ctor and ??_G stand side by side in the file of its one derived class, as CASoundReceiver's do; VC7.1 puts them so only when the constructor is implicit or in the class body (12 trial objects, log 2026-12-25)
       '00f29c10', '004d4c3e', '004d537c', '004e380e', '00a3d460',   # compiler-generated in both PDBs (COMPGEN): CRegionScriptDef() (C_DEFTAB_3F), CSummonableCreatureDef() and CFireballSpellLevelDef() (C_DEFTAB_4F), CClockDef() (C_DEFTAB_10), ~CSharedData of C3DAnimationBlendState (C_OTHTAB_2)
       '00aacf40',   # CASoundReceiver() (kit C_SOUNDMGR_1): the twin of 0x00AAB980 above, ??_G 0x00AACF70 directly behind it in the file of CSoundReceiverLH
       '007ed420',   # ~CCreatureAction_GiveMoneyToThing, compiler-generated in both PDBs (COMPGEN), its one call, 0x007ED677, destroys the temporary in CTCCarriedActionUseGoldBag::OnActionUse 0x007ED560 (kit C_ACTION_6)
       '00982210',   # CCreatureAction_SendMessage(creature, message, target, position, long): both PDBs have it with Clone and the deleting destructor in ai_state_group_actions.obj, the class's PerformAction in creature_action.obj, so written in the class (kit C_ACTION_6)
       '00401690',   # CDiskFileWin32::GetPathname() const: in main.obj in both PDBs, the class's ordinary functions in lib_disk_file_win32.obj, so written in the class; no call in Fable.exe, slot 11 only (kit C_UITABLES_4)
       '007187c0', '008aae80', '008aaef0',   # constructors of NCameraModes::CScriptModuleGoToLookAt (two positions), _Dolly and _DollyThing (C_CAMTAB_1): in FableWin.pdb in the object of their user, the class's own functions in cm_scripting_controls.obj; the first is called in game_script_interface_actions and expanded at 0x007165C7 in tc_scripted_control
       '0056d6e0',   # NCameraModes::~CPhysicsState, compiler-generated in both PDBs (COMPGEN); two lists at +0x24 and +0x28, expanded twice in ~CBase 0x0056E0E0 (kit C_CAMTAB_1)
       '007229d0',   # CTCSmokeGenerator::CGenerationPos copy constructor, compiler-generated in both PDBs (Ego_r.pdb, FableWin.pdb: COMPGEN); no reference in Fable.exe, expanded in __uninitialized_copy 0x00722B70 (kit C_IPTR_1)
       '0084fcf0',   # NCameraModes::CPhysicsTargetModelGoTo(CBase&, const CGameCameraManager&) (C_CAMTAB_1): no reference in Fable.exe, expanded in the constructors 0x00850580 and 0x0085C950 of two classes derived from it (RTTI), which stand in two source files
       '0056e2d0',   # NCameraModes::~CCameraPointModeBase (C_CAMTAB_1): in the class body, as Ego_r.pdb has the deleting destructor that expands it in tc_boast_ui.obj and FableWin.pdb in game_camera_manager.obj, the class's own functions in cm_camera_point_base.obj
       '008caad0',   # CCreatureAction_NymphTeleportOutOfLimbo copy constructor, compiler-generated in both PDBs (Ego_r.pdb, FableWin.pdb: COMPGEN); memberwise copy with the compiler's own table store, called by Clone 0x008CAAA0 (kit C_NYMPH_1)
       # C_ACTION_11, constructors in the class body: the PDBs have the first four in their user's object, the class's own functions in another; 008cf920 is expanded in two source files
       '00925250',   # CCreatureAction_TentacleRise(CThingCreatureBase&): ai_state_group_kraken_attack.obj; expanded in 0x00925170
       '009252c0',   # CCreatureAction_TentacleStrikeInto(CThingCreatureBase&): ai_state_group_kraken_attack.obj; expanded in 0x009251E0
       '008e4b80',   # CCreatureAction_SummonerDead(CThingCreatureBase&): creature_modes.obj; expanded in 0x008DFEF0
       '008cc370',   # CCreatureAction_SheatheWeapons(CThingCreatureBase&): combat_action_summoner.obj in both PDBs; expanded in 0x008CBF00 (CCreatureAction_SummonerSheatheWeapon)
       '008cf920',   # CCreatureAction_TentacleIdle(CThingCreatureBase&): expanded in 0x008CF610 and 0x009250F0
       '008cf990',   # CCreatureAction_TentacleStrikeLoop(CThingCreatureBase&, long): expanded in 0x008CF700; Fable.exe and Ego_r.pdb have it among the functions made on demand, behind the last own function 0x008CF8F0
       '008cfa10',   # CCreatureAction_TentacleStrikeOutOf(CThingCreatureBase&): no reference in Fable.exe, expanded in 0x008CF7D0; the same place in Fable.exe, between the on-demand functions of two classes
       '008abaa0',   # ~CCreatureAction_SitDown: compiler-generated in both PDBs, no store of its own table
       '006f83c0',   # CCombatAction_GenericStrikeResponseBase copy constructor, compiler-generated in both PDBs; both have it in creature_action_register.obj, the hand-written constructors in combat_action_generic_response.obj (kit C_IPTR_3)
       '00c22ef0', '00c23120', '00c23280', '00c24520', '00c24680', '00c247e0', '00c249e0', '00c25230',
       '00c25280', '00c252d0', '00c25320', '00c25370', '00c253c0', '00c25410', '00c25460', '00c254b0',
       '00c25500', '00c25550', '00c255a0', '00c255f0', '00c30300', '00c30350', '00c30450', '00c304a0',
       '00c3b580', '00c3b5d0',   # list classes of libpk, asked by C (C_PKTABLES_2, 26 homes): constructors inline in 00c222d0 00c305e0 00c306d0 00c3b180, destructors in 00c22520 00c30640 00c30730 00c3b1d0; 00c222d0 uses its ten constructors in the order of their addresses, five expanded, five by call
       '00c2b220', '00c2b380', '00c2b4e0', '00c2b8f0', '00c2b940', '00c2b990', '00c2b9e0', '00c2ba30',
       '00c2c170', '00c2c480', '00c2c4d0', '00c2c520', '00c302b0', '00c30400', '00c30dd0', '00c30e20',
       '00c36ab0', '00c36b00', '00c37470', '00c37720', '00c38260', '00c382b0', '00c3aff0', '00c3b040',
       '00c45700', '00c45750', '00c47db0', '00c47e00',   # list classes of libpk, asked by C (C_PKTABLES_3, 28 homes): each expanded in the constructor or destructor of its owner; no constructor has a caller in Fable.exe
       '00c23370', '00c23420', '00c37560', '00c37610', '00c454e0', '00c45590', '00c47b90', '00c47c40',   # IsKeyEqual and IsKeyLess of PKCTRUnkeyedList<T>, four instances: the error text names libpk/PKCTRList.h; only words in class tables
       '00c2ebc0', '00c31810',   # PKCAutoDeleteArray<unsigned long>: the error text names libpk/PKCAutoDeleteArray.h
       '00c304f0', '00c30550', '00c305e0', '00c30640', '00c306d0', '00c30730',   # CRecordList<T>, three instances: constructor and destructor of each stand together, in the order in which the bank's constructor calls them (00c2eeed 00c2eefd 00c2ef0a)
       '00c456b0', '00c46d30', '00c47d10', '00c47d60',   # ambient list classes, asked by C (C_PKLISTS_3): expanded in 00c44f80 00c46860 00c47340 00c473f0, each with its own class table
       '00c45660', '00c46ce0',   # the constructors of two of those ambient list classes, called at 00c44efa and 00c467fc: each stands behind all template members of its file, directly before its own destructor
       '00c478d0',   # ~PKCTRUnkeyedList<CAmbientChannel>, asked by C (C_PKTABLES_3): stores the base table 012b1ab0 and nothing else; expanded in 00c47e00 (00c47e37) and 00c473f0 (00c4744c)
       '00c09ad0',   # ~PKCBinaryDataWriterStream() (kit C_PKTABLES_7): stands among the functions made on demand, behind the members of PKCAutoDelete (0x00C09920, 0x00C099F0) and directly before its own ??_G 0x00C09AE0; expanded at 0x00C09173 in 0x00C09110
       '009e27e0',   # CVertexBufferBase() (C_SHADERTAB_1): Fable.exe has it beside CVertexBufferWin32's constructor of lib_font_manager.obj, FableWin.pdb in Engine_Landscape_Memory_Manager.obj; expanded in 0x009E2830 and 0x00A8E160
       '00a2aa80',   # CPhysicsMeshInfo::CMeshData(const CPhysicsMeshInfo*) (C_OTHTAB_1): FableWin.pdb has it directly behind its first user BeginLoading, Fable.exe away from it among template instances (0x00A2A8F0 .. 0x00A2AC30); expanded at 0x00A25BF6
       '00962920',   # CCreatureAction_IceTrollIcicleAttack(CThingCreatureBase&, CThing&) (C_SIG_4): FableWin.pdb has it directly behind its first user, Fable.exe behind all Update functions of the file among members made on demand; expanded at 0x0096236E in 0x009621F0
       '00982320',   # NEntityEvents::CEventVillagerInteraction's constructor (C_OTHTAB_2): FableWin.pdb has it directly behind its first user AIAction_InteractWith, Fable.exe 0xF10 bytes on among members made on demand; expanded at 0x0098165C in 0x00981410
       '00a643b0',   # CMemoryAllocatorBase::SetCurrentAlignment (E4_VARS_1): FableWin.pdb writes it behind its first user, the constructor, Fable.exe before GFCheckBlackHeight, the first function written in the file: so it stood in the header; expanded in 16 functions
       '00c15740', '00c157f0', '00c2ce60', '00c2cf10',   # IsKeyEqual and IsKeyLess of PKCTRUnkeyedList<CSoundAtmos> and <CSoundAtmosChannel> (C_EVENT_LISTS_1): members of a class template, the error text names libpk/PKCTRList.h; only words in two class tables each
       '00987d50', '00bdaf80',   # CShaderConstantRange() and (long, unsigned long) (C_PRIMTAB_4): FableWin.pdb has them in engine_vs_layout_repeated_mesh.obj and engine_vs_layout_particles.obj, neither the class's own file; expanded in 0x0098D490 and 0x00BDB080, and in 0x00BDAFF0, 0x00BDB260 and 0x00BDB400
       '004da6c8',   # NHitLocations::CHitLocation::~CHitLocation (E4_CALLS_1): compiler-generated in the type records of Ego_r.pdb and FableWin.pdb
       '0045d57d', '004e6cc6',   # operator= of CCameraManagerSetDef and CAreaOfEffectAttackDef (E4_CALLS_1): compiler-generated in both type records; the bodies stay written out
       '008fd30b', '008fd3c7', '008fd62c', '008fd664', '008fd8b2', '008fdaed', '008fdb12', '008fdb55',
       '008fdd72', '008fde9e', '008fe06f', '008fe202', '008fe3cd', '008fe65c', '008fe79e', '008fe7c3',
       '008fe7f0', '008fe8cb', '008fe8f0', '008feb3d', '008febb3', '008fef1d', '008ffcc2', '0090032f',
       '00900760', '00900792', '009007f9', '0090085d', '00900c01', '00900c3b', '00900c76', '00900cf1',
       '00900d28', '00900d63', '00901a18', '009026b5', '00902873', '009030b9', '0090313f', '0090315b',
       '009031de',   # 41 default constructors of CAIStateGroup classes (C_AISTATE_1): compiler-generated in Ego_r.pdb and FableWin.pdb, each expanded in its class's Alloc (agents/C/state/AISTATE_1_MAY.tsv; read again by A, oc/rd/maychk.py)
       '004538cb', '00455cd1', '004e284b', '004e3e2a', '004e1195',   # default constructors of CTargetingDef, CMaterialDef, CFlammableDef, CTrapDef, CTavernGameCardBaseDef (C_DEFTAB_2F): compiler-generated in Ego_r.pdb and FableWin.pdb; not expanded, each class's Alloc jumps to it
       '00987e20', '009be1e0',   # ~CPixelShader and ~CVertexShader (C_SHADERTAB_1): written in the class headers; FableWin.pdb has both in Engine_landscape.obj, not in the classes' own objects; both expanded in ~CEngineScreenEffectColourFilter 0x00B5A0D0
       '008feb6b',   # CAIStateGroup_GoToBed() (C_AISTATE_1): compiler-generated in Ego_r.pdb and FableWin.pdb; its Alloc 0x00901EF7 jumps to it
       '008fdc43',   # ~CAIStateGroup_LightHomeCandle and ~CAIStateGroup_TrollBase (C_AISTATE_1): compiler-generated in Ego_r.pdb and FableWin.pdb; neither stores its own class table
       '00419680',   # CBulletTimeManager::IsBulletTimeActive: Ego_r.pdb and FableWin.pdb have it in its user's object main_game_component.obj, the class's own functions in bullet_time_manager.obj; expanded at 0x005DC260, 0x0073A6B1 and 0x007EA302
       '008fe616', '009009ea', '00902fe8', '0090143e', '008fe477',   # constructors of CAIStateGroup_ServeFood, _MinionBehaviourCrowdBase, _JackOfBladesBase, _VersusScorpionKing and ~CAIStateGroup_VersusEnemyBase (C_AISTATE_2): compiler-generated in Ego_r.pdb and FableWin.pdb
       '009002a5',   # CAIStateGroup_SellToBuyer() (C_AISTATE_1): compiler-generated in Ego_r.pdb and FableWin.pdb; its Alloc 0x009025B1 jumps to it
       '00b31d10',   # CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo: FableWin.pdb has it in its user's object Engine_Primitive_Renderer.obj; no call in Fable.exe, expanded at 0x00B3270C in CEnginePrimitiveRenderer::FrameStart 0x00B32660
       '008fec21', '008fec9c', '008fed07', '008fed51', '008feed3', '008fefb9', '008ff003', '008ff04d',
       '008ff09a', '008ff38b', '008ff418', '008ff4a2', '008ff4ec', '008ff53a', '008ff588', '008ff9f2',
       '008ffa3c', '008ffa86', '008ffad0', '008ffb1a', '008ffba4', '008ffc78', '008ffd84', '008ffdce',
       '008fff74', '008fffbe', '009000bc', '00900173', '009001f2', '00900412', '0090054e', '00900647',
       '009008c1', '0090090f', '00900ab7', '00900e1e', '00900eec', '00900f5e', '00900fac', '0090107a',
       '00901226', '00901274', '009012c2', '00901310', '0090135e', '009013ac', '0090148c', '009016d9',
       '00901783', '009018b8', '00901a89', '00901e85', '00903095', '00903177', '00903216',   # 55 AI state constructors of C_AISTATE_3 and C_AISTATE_4 (agents/C/state/AISTATE_3_4_MAY.tsv): compiler-generated in Ego_r.pdb and FableWin.pdb; each Alloc jumps to its constructor
       '00710560',   # C3DAnimationTransitionState::SetStartState(CIVCountedPointer): written in the shared header; Ego_r.pdb and FableWin.pdb have it in its user's object animate_thing.obj, the class's own functions in lib_3d_animation_state.obj; expanded in 0x0070D940
       '00c162a0',   # destructor of the audio request class at +4 (0x00C167C0): no PDB has the audio library; its home stands with the sound player at 0x00C161A0, and 0x00C2D3B0, the destructor of the instance manager 94 KB behind it, has it expanded too (0x00C2D3E7, its unwind code 0x01213AE2 and 0x01213B13 jumps to it): two files expand it
       '00c0a250', '00c0a300',   # IsKeyEqual / IsKeyLess of the class template PKCTRUnkeyedList over the stream sound bank: the error text names the header PKCTRList.h (0x012B1D14); only slots 2 and 3 of the tables 0x012B1C98 and 0x012B1DE0; the same case as 00c15740 00c157f0 00c2ce60 00c2cf10
       '00903265',   # ??1CAIStateGroup_JackOfBladesStage1: compiler-generated in the type records of Ego_r.pdb and FableWin.pdb; only call from the deleting destructor 0x00903249 (table word 0x0128D6B4); C_AISTATE_4
       '008fe862', '00901658', '00901867', '009030cb', '0090310e', '009031ba', '00902907', '00902d2f',
       '00902d03', '008ffd3a', '008fd38f', '008fee89', '008ff5d6', '008ffbee', '008ffcf0', '00900129',   # sixteen default constructors of CAIStateGroup_ classes with an Alloc factory (R1): compiler-generated in the type records of Ego_r.pdb and FableWin.pdb; C_AISTATE_5
       '008fe094', '008fe394', '009016b6', '0090332e', '00903383', '00902eef', '00902f49', '00901750',
       '009017f2',   # nine destructors of CAIStateGroup_ classes: compiler-generated in the type records of both PDBs, called only by the deleting destructor in slot 0 of the class's own table; C_AISTATE_5
       '008fd804', '008fd829', '008fd84e', '008fdac8', '008fdb7d', '008fe30c', '008fe331', '008ff0e4',
       '008ff12e', '008ff7e0', '0090059c', '0090095d', '00900a6d', '009010c4', '0090181d', '00902825',   # seventeen default constructors of CAIStateGroup_ classes: compiler-generated in the type records of Ego_r.pdb and FableWin.pdb, each writes its class's own table; C_AISTATE_6, C_AISTATE_7
       '008fe006', '009ffb50', '008d4740',   # ~CAIStateGroupBehaviourBase, CManagedTextureOwner(), ~CGameScriptThing: compiler-generated in the type records of both PDBs; C_AISTATE_6, C_SURFCACHE_1, C_OTHTAB_1
       '00a00600',   # CManagedTexture(): expanded in the texture manager (0x009FE3A2) and in the surface composition manager (0x00B2C446, 0x00B2DB1E), in whose object FableWin.pdb has it
       '0083ad90',   # ~NHeroStatModifierEvent::CBase: expanded in CThingGameObject::OnHit (0x0083A7BB) and in tc_entity_events (0x00810DB2, 0x00811922)
       '006920f0', '00692120', '00692170', '006921b0', '006921f0', '00692230', '00692270', '006922c0',
       '00695400', '006955f0', '00695690', '00692150', '00692190', '006921d0', '00692210', '00692250',
       '006922a0', '006922e0', '006953e0', '00695480', '006954f0', '00695560', '006955d0', '00695670',
       '00695710',   # NCreatureAction::CActionEvent* constructors, GetHook and Alloc: bodies of the class (header). FableWin.pdb and Ego_r.pdb have them in creature_action_base.obj, the object of their user, while Dispatch and SetDataFromString of the same classes stand in creature_action_events.obj; C_EVENTTAB_1
       '009009a7',   # CAIStateGroupBehaviourBase(): compiler-generated in the type records of Ego_r.pdb and FableWin.pdb; C_AISTATE_7
       '008ac3c0',   # C_ANIMTAB_1: header functions, in both PDBs in the object of their user, not in their class's own object
       '007f0660', '007f06d0', '007f05c0', '007f05e0', '007f0630', '008ae330', '008ae1b0', '0066a5b0',
       '0066a7b0', '0066a7e0', '0066a650', '0066a660', '0066a670',   # C_ACTION_12: combat action functions the PDBs have in tc_resurrection_item, creature_modes and thing_creature_base; the classes' own file is combat_action_generic_response
       '005df6b0',   # C_ANIMTAB_1: written in the class; in FableWin.pdb among the functions emitted on demand behind their first user, not with the class's written-out ones; expanded in 0x005DDD30 and 0x005DF6D0
       '005df900',   # C_ANIMTAB_1: as 005df6b0; expanded in StatRegisterClass (0x005DE998) and in 0x005DF930
       '0065edba',   # C_VTASKTAB_1: written in the class; both PDBs have it in tc_village.obj, the class's written-out functions in village_tasks.obj
       '00b31d80',   # C_OTHTAB_1: default constructor, compiler-generated in both PDBs
       '00529ad0',   # C_THINGTAB_1: destructor, compiler-generated in both PDBs
       '00529c20',   # C_THINGTAB_1: written in the class; both PDBs have it in thing_manager.obj, the class's written-out functions in thing_marker.obj
       '00497850', '00497860',   # C_NAVTAB_1: written in the class; in both PDBs among the functions emitted on demand (FableWin.pdb: behind the first user, before the file's next written functions)
       '00827040',   # C_MAPTAB_1 (A 2026-12-26): copy constructor of CScriptedMapBrush, compiler-generated in the type records of Ego_r.pdb and FableWin.pdb
       '00458b9d',   # C_TABREST_1 (A 2026-12-26): destructor of CHeroCombatDef, compiler-generated in the type records of Ego_r.pdb and FableWin.pdb
       '00b7a880', '00b7add0',   # C_PRIMTAB_4, compiler-generated in both PDBs (CTriangleStripifierBase, CTriangleStripifier2)
       '00b29720',   # C_PRIMTAB_4, ??0CEngineLayerRenderer: Engine.obj behind CEngine::Initialise in FableWin.pdb, the own functions of the class in Engine_Layer_Renderer.obj; expanded 34 times in 0x00B26360
       '00c3d970', '00c3cea0',   # GameCODA records, owner 2026-12-26 (EXTRA_RULES): ??0CCoda3DSource 0x103 compiler-generated, ??0CCodaEnvironment written in the class body; CodaContext.obj, selection 2, bytes equal
       '00996d80', '009c7060',   # C_STREAMTAB_1 (2026-12-26): ~CDataOutputStream and the copy constructor of CCompressorZlib, compiler-generated in Ego_r.pdb and FableWin.pdb
       '00a0a8f0',   # C_OTHTAB_1 (2026-12-26): default constructor of CSystemFont, compiler-generated in Ego_r.pdb and FableWin.pdb (R1 without an Alloc factory)
       '004dc9d2',   # C_SHOTTAB_1: ~CTCShotDefinitionProjectile, compiler-generated in both PDBs (Ego_r.pdb type 0x2FF93, FableWin.pdb type 0x32B79)
       '00900bef',   # C_AISTATE_2, rule R1: default constructor of CAIStateGroup_HoverMovementBase, compiler-generated in both PDBs (Ego_r.pdb type 0x53AE6, FableWin.pdb type 0x5F5E6); expanded in 0x0090295A and 0x0090310E
       '00902fb9',   # C_AISTATE_1, rule R1: default constructor of CAIStateGroup_CreatureUseCoverBase, compiler-generated in both PDBs (Ego_r.pdb type 0x5338A, FableWin.pdb type 0x5EE8A); called from six constructors and Allocs
       '00901596', '00901635', '00927be0',   # C_AISTATE_2: ~CAIStateGroup_StealStealableItem, ~CAIStateGroup_RecoverStealableItem and ~CAIStateGroup_GazeAtWork, compiler-generated in both PDBs (Ego_r.pdb 0x53E07 0x53E1C 0x536EC, FableWin.pdb 0x5F907 0x5F91C 0x5F1EC)
       '00456ffe', '00479574', '00471f60',   # C_OPINIONVEC_1: default constructors of COpinionSourceDef and COpinionDeedReactionDef and the copy constructor of COpinionDeedReactionDef, compiler-generated in both PDBs (Ego_r.pdb 0x1BEF9 0x1A74C, FableWin.pdb 0x1CAF7 0x1B192)
       '00458aa7', '00458c19', '00461f7c', '00462451', '004625fd', '00462e2d', '00461bb7',   # C_HEROCOMBAT_1: default constructors of CHeroCombatDef and CMeleeCombatAbilityDef, operator= of CHeroCombatDef, CMeleeCombatAbilityDef, CMeleeCombatKnockdownEffects, CPlayerInventoryDef and CCombatAbilityBlockingData, compiler-generated in both PDBs
       '00739760',   # C_HEROCOMBAT_1: copy constructor of CCombatAbilityBlockingData, compiler-generated in both PDBs
       '004e2763', '004e3ee1', '0075fc40',   # C_CTCLIST_1: destructors of CTCDHeroSuit, CTCDExplosion and CTCCameraPointScriptedSpline, compiler-generated in both PDBs
       '008fd8d7', '008fe5dd',   # destructors of CAIStateGroup_MeleeCombatNearbyBase and CAIStateGroup_EatAtTable, compiler-generated in both PDBs (C_AISTATE_2)
       '004d7a76',   # NPlayerTargeting::CTargetPoint::CTargetPoint, in tc_register.obj and expanded in 0x00804020 of tc_targeting_player.obj (C_CTCLIST_1)
       '009e1690',   # 2026-12-27, C_STATICS_2: constructor written inside its class: in FableWin.pdb's lib_render_manager_2d.obj it stands directly behind its first user, the initializer of GVertexShaderConstantLayoutEmpty (numbers 165, 166); VC7.1 /Od writes that order only for the in-class form (compiled here: both out-of-class forms stand before every initializer), and none of 184 free functions of FableWin.pdb's objects stands behind an initializer; Fable.exe expands it in 0x01224140
       '00cd4490',   # 2026-12-27, C_SCRIPTCTOR_1: CCounter::CCounter, written inside its class: in FableWin.pdb's register_scripts.obj it stands directly behind its first user CBanditCommentMarker::Main (numbers 2189, 2190), GetCounter behind another first user (6520), and the members nobody uses (operator<=, operator>=, operator<) are not in the object; Fable.exe expands it in 0x00D90290, 0x00D907B0, 0x00EFCC50
       '00ac5190', '00aced20', '00a87140',   # C_ANIMPHYS_1 (account C, 2026-12-27): CMapFilenames' and C3DOptimisedMeshBase's constructors are compiler-generated in both PDBs (R1); ~CPhysicsFacesSegmentLeaf is written in the class: Ego_r.pdb's lib_physics_mesh_segment.obj keeps the unused ~CPhysicsFacesSegmentBranch as function 3 and has no ~Leaf (expanded in its deleting destructor)
       '00f344c0', '00414f30',   # account C, 2026-12-27: CFeatDef's constructor is compiler-generated in both PDBs (R1, C_SCRIPTSPAWN_1); CConsoleCommandBase's (C_INPUTCON_1) is written in the class: FableWin.pdb has it in its user's object global_console.obj, Fable.exe expands it in 0x006BBC30, a function of another file
       '00a5b760',   # C_FILEFONT_1 (account C, 2026-12-27): CCachedFile's copy constructor is written in the class: FableWin.pdb's lib_cached_file.obj has it as function 13, directly behind Clone (12), its first user, and before Copy (14); Ego_r.pdb's object has no such function, Clone expands it
       '009a4140',   # C_FILEFONT_1 (account C, 2026-12-27): CFontBank's constructor is compiler-generated in both PDBs (R1); Fable.exe expands it in 0x009A3C20 and 0x00AB8E10
       '00a2cfa0', '00a2cfe0',   # C_GRAPHBANK_1 (2026-12-27): constructor and destructor of CMeshBankStateBlock::CLODStateBlock, made by the compiler in both PDBs' class records (rule R1)
       '00a43580',   # C_GRAPHBANK_1 (2026-12-27): CLipSyncDataBankEntry::CData's constructor, in the class: FableWin.pdb lib_lipsync_data_bank.obj has it (47) behind its first user BeginLoading (45), among the header functions that one uses; no reference in Fable.exe, which expands it in 0x00A42980
       '00478132',   # CHeroStatsDef::operator= (C_HEROEXP_1): compiler-generated in both PDBs' class records; left undeclared, VC7.1 writes the 507 bytes of Fable.exe with every call right (tried by A 2026-12-27)
       '00687310', '00405d30',   # both C_OPENTAB_1: CMessageEvent's copy constructor is compiler-generated in both PDBs' class records, and left undeclared VC7.1 writes the 189 bytes of Fable.exe (tried by A 2026-12-27); CMemoryFile::IsOpen stands in the class: in both PDBs in the object of its user, user_profile_manager.obj, while the class's own functions are in lib_memory_file.obj
       '005177e0',   # CMemoryFile's default constructor (C_OPENTAB_1): FableWin.pdb has it in world_map.obj alone, directly behind its first user, and the class's own functions in lib_memory_file.obj; expanded in other files
       '004e3c6e',   # ~CTCContainer (C_CTCPLAIN_1): compiler-generated in the class records of Ego_r.pdb and FableWin.pdb
       '0085c360', '00868430',   # copy constructors of two combat actions (C_COMBATACT_1): compiler-generated in the class records of Ego_r.pdb and FableWin.pdb
       '008e48d0', '008e4940',   # constructors of two Guildmaster actions (C_COMBATACT_1): FableWin.pdb has each in creature_modes.obj directly behind its first user, the classes' own functions in combat_action_rival_heroes.obj; Fable.exe has them expanded in 0x008E20F0 and 0x008E24F0
       '004d5eca', '004d6320', '004d6638', '004de8c2', '004dff04', '004e06c3', '004e1516', '004e1748',
       '004e2170', '004e373b', '004e424b', '004ebba3', '004ecafd', '006b2a70',   # constructors and destructors of ten definition classes and CIDrawEnvironment (C_OPENTAB_2): compiler-generated in the class records of Ego_r.pdb and FableWin.pdb
       '0044bc10', '004f9d15',   # default constructors of CPlayer and CCardPositionsDef (C_OPENTAB_2): compiler-generated in the class records of Ego_r.pdb and FableWin.pdb
       '004663ae', '004e78d4', '004e793c',   # assignment of NSpeechGainManager::CDialogueLayerDef, constructors of CSkeletalMorphs and CParticleMorphs (C_OPENTAB_2): compiler-generated in the class records of Ego_r.pdb and FableWin.pdb
       '00711fd0', '00717e60', '00903660', '00903610', '00905130', '009036a0',   # C_ACTPTR_1: OnActivate of CTCScriptedControl::CActionBase, in FableWin.pdb (tc_scripted_control.obj 42) between the constructor 41 and the compiler's deleting destructor 45, where only virtual functions of the class body stand (the four objects of Ego_r.pdb named here before were folded functions of other classes); constructor of NTCScriptedControl::CScriptConversation, compiler-generated in both PDBs; four constructors of action classes, in FableWin.pdb directly behind their first user in script_resource_object_scripted_thing.obj
       '006b7380',   # C_OPENTAB_6: destructor of CEnvironment, compiler-generated in the class records of Ego_r.pdb and FableWin.pdb
       '007a6650',   # constructor of CMessageOnMeshReplaced (C_APPEAR_1): FableWin.pdb has it directly behind its first user ReplaceMeshByIndex (13, 14), with GetType and the compiler's functions of the class behind it; Fable.exe expands it in 0x007A69F0 and never refers to the copy
       '004d483f',   # constructor of CTCSwitchableNavigation: FableWin.pdb has it in its user's object tc_register.obj behind Alloc (1344, 1346), with the in-class functions of the class behind it (1347 to 1350); tc_switchable_navigation.obj has the destructor and five more functions of the class, but no constructor
       '004dabbc',   # constructor of CTCActionUseBed: FableWin.pdb has it in its user's object tc_register.obj behind Alloc (246 to 248), with the in-class functions of the class behind it (249 to 251), Ego_r.pdb in the same object; tc_action_use_bed.obj has the destructor and the written members, but no constructor in either
       '00b7c510', '008c95b0', '0069dfe0',   # written in a header, by the source lines of FableWin.pdb (coordinator/srclines.py, 2026-12-27): SetupSeaBackgroundShaderConstantsAndFog engine_water_renderer_inline.hpp 769, CCreatureAction_BanditKingUnstuck's constructor combat_action_bandit_king.hpp 77, NCameraModes::CScriptedControl's constructor cm_scripted_control.hpp 20
       '00404720',   # CStringParser's constructor with a CCharString: lib_string_parser.hpp 134 in FableWin.pdb (srclines.py; asked by C, C_PARSERCTOR_1)
       '00450bba',   # ~CAnimationEntry: animation_set.hpp 80 in FableWin.pdb (srclines.py; asked by C, C_PARSERCTOR_1)
       '00456ce1',   # COpinionReactionMaskDef constructor: compiler-generated in the class records of both PDBs, no source line (R1; asked by C, C_OPINIONMASK_1)
       '00403510',   # ~CSystemManagerInit: compiler-generated in the class records of both PDBs, no source line (R1; asked by C, C_SHARED_1)
       '008abba0',   # CTCTargetingAI::SetScriptTargetOverride: tc_targeting_ai.hpp 23 in FableWin.pdb (asked by C, C_GSITAB_1)
       '0045dd05',   # COpinionReactionMaskDef::operator=: compiler-generated in the class records of both PDBs, no source line (R1; asked by C, C_OPINIONMASK_1)
       '00453815', '0045389e', '00453c20', '004dffc3', '004e001a', '004e05ad', '004e066c', '004e0f52',
       '004e1367', '004e1a26',   # ten operator= of definition classes: compiler-generated in the class records of both PDBs, no source line, each called only by its class's Copy (R1; asked by C, C_HOMENAME_1)
       '00c309e0',   # ~CLoadMessage of libpk (C_SHARED_1B), the same case as 00c09ad0: expanded at 00c3097d in ~CLoadLog, its only caller its own ??_G 00c30a90; compiled without /Gy an ordinary destructor lies in one block with the members of the file (00c307e0 to 00c30940), here inline functions stand before and behind it (00c309d0, 00c309f0)
       '004fa860', '004fa7f0',   # ConvertFromOld of the two map headers: FableWin.pdb has their lines in file_format_map.hpp 201-211 and 173-182 (C_HOMENAME_3)
       '00933280',   # CTCVillage::SetGuardWarningHero: FableWin.pdb has its line in tc_village.hpp 246 (C_ALIVESLOT_1)
       '006aeb10',   # C_GETSUBDEF_1: header function, FableWin.pdb lib_definition_string.hpp 86
       '00c5dfe0', '00c5e0c0', '00c5e130', '00c5e1c0', '00c5ed80',   # C_SALOUTKS_1: written in the class; CODAApi.lib and CODAApiDbg.lib SalOutputKS.obj hold it pick-any, the .cpp functions strong
       '0070b800', '0070b990',   # C_SHARED_2A: compiler-generated in both PDBs' type records; the object of 0x0070E710 writes them in Fable.exe's order (R1)
       '00b43720', '00b43870', '00b439c0',   # C_WEATHER_1: engine_world_map_inline.hpp lines 163-190, 195-222, 228-262 in FableWin.pdb
       '005b3440',   # C_MAPPOS_1: lib_definition_string.hpp line 78 in FableWin.pdb
       '00ad4c40',   # C_QUADRICS_2: compiler-generated in both PDBs' type records, no lines in FableWin.pdb (R1)
       '0070bd30',   # C_SHARED_2A: animate_thing.hpp line 223 in FableWin.pdb
       '0099cc40',   # C_ONEFILE_2: CWideStringData(text, length), FableWin.pdb lib_wide_string.hpp line 54; no caller in Fable.exe
       '00c5dfd0', '00c5dff0', '00c5e000', '00c5e180', '00c5e3f0',   # C_SALOUTKS_2: written in the class; pick-any in CODAApi.lib and CODAApiDbg.lib SalOutputKS.obj, equal bytes in CODAApi.lib
       '004f9cfc',   # C_CARDPOS_1: ~CCardPositionsDef, compiler-generated in both PDBs' type records, no lines in FableWin.pdb (R1)
       '00ef3f00',   # C_THINGCONSCIOUS_1: CPersonalScript_EmptyScript::CLeader::Main, FableWin.pdb jonathan_test_scripts.hpp lines 1375-1400 (body in the class, register_scripts.obj)
       '00ef1c10', '00ef2030',   # C_PREDICATE_1: GetParentScript of CPersonalScript_EmptyScript::CBanditWalker and CCinemaMan, FableWin.pdb jonathan_test_scripts.hpp lines 762 and 840 (binding macro in the class, register_scripts.obj)
       '00d907b0', '00d90b30',   # C_LASTTABLES_1: CQ_HobbeCaveScript::CJamesCommentMarker::Main and CJamesCommentMarkerAdv::Main, FableWin.pdb q_hobbecave.hpp lines 1700-1740 and 1751-1792 (body in the class, register_scripts.obj)
       '006f89f0',   # C_LASTTABLES_2: copy constructor of CCreatureAction_SummonerFlameSlice, compiler-generated (COMPGEN) in the type records of Ego_r.pdb and FableWin.pdb; no source lines in creature_action_register.obj
       '00ef4320', '00ef5cb0', '00ef87d0',   # C_EMPTYSCRIPT_1: Main of CPersonalScript_EmptyScript::CMeanBandit, CLookAtMe1 and CUndeadFellow, FableWin.pdb jonathan_test_scripts.hpp lines 1430-1448, 796-811 and 1521-1540 (body in the class, register_scripts.obj)
       '00ce0600', '00d1f610', '00d38f70', '00d62480', '00d701c0', '00d706e0', '00d71b30', '00d82640',
       '00d9bf60', '00daf080', '00db2b10', '00db3fa0', '00dc4d70', '00dc5f80', '00dce230', '00de9690',
       '00de6c20', '00dea3f0', '00de4cb0', '00dee2e0', '00df0200', '00df1830', '00df2380', '00e12580',
       '00e17840', '00e33ea0', '00e383a0', '00e4a060', '00e4a280', '00e6fc40', '00e70460', '00e70bc0',
       '00e740c0', '00e7bb30', '00e8bef0', '00e95e80', '00e998f0', '00ea0b10', '00ea0090', '00eac5b0',
       '00eacf00', '00eabb30', '00eadbb0', '00eaafe0', '00ea8f40', '00eb8900', '00eb7b00', '00eb55d0',
       '00eb3f40', '00eb2140', '00ebe620', '00ebfd10', '00ec0ba0', '00ec1ef0', '00ec42f0', '00ec46b0',
       '00ecb0e0', '00ec8300', '00ec9d30', '00ecd530', '00ec5de0', '00ecd9e0', '00ec68a0', '00ece7f0',
       '00edf3a0', '00edfa00', '00eed8b0', '00ee0c50', '00ee3b20', '00ee3ee0', '00ee3fc0', '00ee06b0',
       '00ee0a20', '00ee3140', '00efeb60', '00efe700', '00efe8d0', '00efbe20', '00efb8c0', '00efcc50',
       '00ef71e0', '00ef3200', '00ef7be0', '00ef80a0', '00ef54a0', '00ef5670', '00ef12f0', '00ef3000',
       '00ef84d0', '00ef45b0', '00ef7800', '00ef2ba0', '00ef7600', '00ef2290', '00ef3840', '00ef1e10',
       '00ef25e0', '00ef34a0', '00ef8d30', '00ef3aa0', '00ef1690', '00efb360', '00eff4d0', '00f000e0',
       '00f04cc0', '00f051d0', '00f01c50',   # 107 entity script functions whose body stands in the script's .hpp (FableWin.pdb, register_scripts.obj; C's MAY.tsv of 28 Dec, every line read again here)
       '00812890',   # CGroupMemberData constructor: tc_creature_group.hpp line 14 in FableWin.pdb; expanded in AddNewMember at 0081307a (C_NR403_1)
       '0043e0a0', '006dd6c0', '007e7ed0',   # C_NR407_4: destructors of CMiniMapDisplay::CMarkerInfo, CCreatureAction_ShowToSheatheTrophy, CTCFireheartMinigame, compiler-generated in the type records of Ego_r.pdb and FableWin.pdb (R1)
       '008702d0',   # C_NR3P3_1: CThingComponentSet::CEntry default constructor, thing_component_set.hpp line 22 in FableWin.pdb; expanded in 00870480
       '004dcd2b',   # C_NR407_2: ~CTCKrakenTentacle, compiler-generated in the type records of Ego_r.pdb and FableWin.pdb (R1)
       '00459e46',   # C_NR402_2: ~CPlayerGuiDef, compiler-generated in the type records of Ego_r.pdb and FableWin.pdb (R1)
       '0083af60',   # C_NR3P3_1: CHitParameters::GetPHitMaterialDef, hit_parameters.hpp line 123 in FableWin.pdb
       '0047040e', '007df380',   # compiler-generated in the class records of both PDBs (CSoundMap default constructor; CCreatureAction_UseWallMount destructor), C_NR407_1
       '00c48770', '00c48d90',   # members the compiler writes itself for the request record of the sound library, compiler experiment with bytes equal to Fable.exe, C_NSOUND_2
       '004936ec',   # compiler-generated in the class records of both PDBs (operator= of CSubtitleRenderer::CEmbeddedHighlight), C_NTEXT_8
       '0042b1a6',   # member template with its lines in lib_definition_manager.inl 59-69 (FableWin.pdb), CDefClassBase::GetSubDef<CWeaponDef>, C_GETSUBDEF_3
       '0047ce40',   # STLport 4.6 _algobase.h, inline overload std::fill for unsigned char; expanded in 0x0040E3A0, called in 0x00485B6C and 0x00485F3A, C_ONEFILE_3
       '0090c780',   # tc_village.hpp line 228 in FableWin.pdb, CTCVillage::SetGuardFollowingPlayer; C_NCURE_8
       '00c169d0', '00c16b10', '00c48860',   # libpk header named in the error text of Fable.exe: PKCAutoDeleteArray.h lines 57 and 77, PKCMailbox.h line 63; C_NSOUND_2
       '00a9c980',   # written by the compiler in both PDBs; called from the deleting destructor of C3DMeshFileDummyObjectChunk 0x00AAB1A0; C_NGDEL_1
       '00a9c9a0', '00a9d3f0',   # written by the compiler in both PDBs: ~C3DMeshFileDummyObjectChunk, ~C3DMeshFileConvexVolumeChunk; C_NGDEL_1
       '008ceb50',   # tc_bullet_time.hpp line 35 in FableWin.pdb, CTCBulletTime::SetPItemRemoved; C_NIPT2_1
       '0065fbe1',   # class body in tc_village.cpp 2308-2314, FableWin.pdb writes it on demand (number 979 of tc_village.obj); C_NMIX_17
       '004615fb',   # tc_hit_locations_def.hpp 129-140 in FableWin.pdb, CArmourDef::Transfer; C_NR402_1
       '004ae2a0',   # implicit constructor in both PDBs, CSkeletalMorphResourceManager; C_NCURE_18
       '00af7c50', '00af7c10',   # decal.hpp in FableWin.pdb: CDecal::ClearAll lines 117-120, ~CDecal line 30
       '00415d90',   # CDefString::ToWideString: inline in lib_definition_string.hpp line 67 (FableWin.pdb, display_engine.obj); 0x006BE080 expands it (C_NHARD_4)
       '005ed440', '006f17a0', '0074d0d0', '007898a3', '0084b1c0', '0085ab00', '008abc90', '0091c080',   # small setters of eight classes, inline in their headers by the line table of FableWin.pdb (C_NIPT2_2)
       '006f2f60',   # ~CombatDialogueManager: compiler-generated in the type records of FableWin.pdb and Ego_r.pdb, no line (R1, C_NHARD_2)
       '008bd610', '006614f0', '006dfda0', '006e1b10',   # inline in their headers by the line table of FableWin.pdb: tc_will_lightning.hpp 32 (C_NIPT2_2), lib_world_coord_tools.hpp 24-29, particle_emitter.hpp 154 and 43 (C_NHARD_4)
       '004048e0', '004d4033', '0082c4c0', '00b288c0',   # constructors inline in their headers by the line table of FableWin.pdb: lib_colour.hpp 36, tc_shop.hpp 15-24, mini_map_display.hpp 26; CEngineComponentParams is compiler-generated in both PDBs (R1) (C_NTEXT_1)
       '0058148d', '00689370', '00612980',   # C_NTEXT_2: tc_haste.hpp 17 and math.h 520 by the line table of FableWin.pdb; the copy constructor of CTCInventoryMap::CUIMiniMapMarker is compiler-generated in both PDBs (R1)
       '00806ae0',   # the copy constructor of NPlayerTargeting::CTargetPoint: compiler-generated in both PDBs, no line (R1, C_NTEXT_9)
       '00455c43', '00457b35', '00457e3a', '004584c7',   # implicit default constructors of definition classes (compiler-generated in both PDBs' type records, no source lines in FableWin.pdb; one caller each, the class's Alloc); kit C_NCURE_2
       '00a695c0',   # constructor of CVolumeTexture, written on demand from lib_volume_texture.hpp line 48 (FableWin.pdb); for C_WCURE_13
       '00f28ba0', '00f34f80', '00f35780',   # implicit copy constructors of CHeroSoulsWaveDef, CArenaRoundDef, CHeroSoulsRoundDef (COMPGEN in both PDBs, no source lines); for C_NCURE_14
       '00661600',   # CTCPerceiveThing::IsThingPerceived, inline on tc_perceive_thing.hpp line 41 (FableWin.pdb); for C_ONE_01
       '00661720', '00668a80',   # inline in animate_thing.hpp by the line table of FableWin.pdb: CAnimateThing::IsInterruptable line 281, IsMainAnimFinished line 305; C_ONE_15
       '004347d0',   # inline in lib_coord.hpp 387 (FableWin.pdb), C3DVector::ToC2DCoordI; C_ONE_05
       '00a8d190',   # inline in lib_handle_based_memory_pool.hpp 221 (FableWin.pdb), ~CScopedMemoryHandle; C_ONE_05
       '00a03870',   # inline in lib_handle_based_memory_pool.hpp 224 (FableWin.pdb), CScopedMemoryHandle::Clear; C_ONE_05
       '00a0a610',   # inline in lib_mesh_bank_manager.hpp 35 (FableWin.pdb), CMeshBankManager::CMeshDataBankInfo::Sizeof; C_ONE_05
       '004ae3e0',   # compiler-generated in both type records, ~CMusicManager; C_ONE_07
       '0051d530',   # compiler-generated in both type records, ~CNavigationAreaUpdate; C_ONE_07
       '004e786c',   # compiler-generated in both type records, CTextureMorphs(); C_ONE_07
       '005199e0',   # compiler-generated in both type records, CNavigationAreaUpdate::CSwitchableBlockage copy constructor; C_ONE_07
       '00c17740',   # libpk header named in the error text of Fable.exe: PKCAutoDelete.h line 32; C_NSOUND_3
       '00708a30',   # compiler-generated in both type records, ~CEnginePrimitiveAnimatingMesh; C_ONE_02
       '0078ab20',   # compiler-generated in both type records, ~CCreatureAction_HeroLoadRangedWeapon; C_ONE_02
       '009f1560',   # ~CCodeSectionManager: compiler-generated in Ego_r.pdb and FableWin.pdb, no store of its own class table in Fable.exe; one caller, 0x009F1543 (C_ONE_07)
       '007813d0',   # copy constructor of NFire::CFirePoint: compiler-generated in Ego_r.pdb and FableWin.pdb, no source lines (C_ONE_09)
       '00719c30',   # ~CCreatureAction_SummonerLightningOrbInto: compiler-generated in Ego_r.pdb and FableWin.pdb, no source lines (C_ONE_09)
       '0080e480',   # CThingFilter_IsAffectedByExplosions::operator(), written in the class body: tcd_explosion.cpp 124-134, but function 75 of the object, behind CTCDExplosion's functions of lines 175-729 and directly behind its user (C_ONE_09)
       '00ed43d0',   # CV_StatueMasterScript::GetAngleBasedOnTimeOfDay: v_statuemaster.hpp 47-58 in FableWin.pdb (register_scripts.obj), expanded in 0x00ED4420 (C_ONE_04)
       '00c40f50',   # sal_gainToLevel: pick-any section in three objects of the GameCODA SDK's CODAApi.lib, 64 bytes as in Fable.exe, expanded in 0x00C42F50 (C_ONE_04)
       '008cc280', '00927dd0', '009f99c0',   # destructors marked compiler-generated in Ego_r.pdb and FableWin.pdb, no source line (C_ONE_10): CModeSummonerLightningOrb, CCreatureAction_ShopkeeperPutAway, CProfileTreeEntry
       '004ae760', '0041c7b0',   # inline: ~CScriptConversationManager in script_conversation_manager.hpp 53 (FableWin.pdb), _List_iterator_base::_M_decr in the class body of STLport's _list.h (C_ONE_15)
       '00a16960',   # compiler-generated copy constructor of CNavQuadTreeMap in Ego_r.pdb and FableWin.pdb, no source line (C_ONE_11)
       '0049c9b0', '00960f80',   # inline: CWorld::SetGuildSealRecallPos world.hpp 596 (FableWin.pdb), the constructor of CThingFilter_IsOpinionSourceWithFreshDeed written in its class body, line 52 but behind the file's last ordinary function (C_ONE_13)
       '00bc9b80', '00bc9c30',   # inline in their headers (FableWin.pdb): CEngineTreeFilerBase::FindID engine_tree_filer.hpp 329-350, the constructor of CEngineSubPrimitiveSpriteTrail engine_primitive_manager_sprite_trails.hpp 80 (C_NCURE_14)
       '00aeb2d0',   # NOT inline in retail: CParticleEmitterList::FindVisible is particle_engine.cpp 316-366; pick-any only because PreparePrimitives (0x00AEB990, same .cpp file) is equal to Fable.exe only with this body in its unit (244 bytes, 259 when it is only declared), so its object holds an identical copy; strong again when the two are one unit (C_ONE_11)
       '00bf63e0',   # NOT inline in retail: ~CLandscapeBackgroundLoadTask is engine_landscape_background_tree_node.cpp 21-28; pick-any only because its deleting destructor 0x00BF8C10 (same .cpp file, written on demand) has this body in place in Fable.exe, so each object that deletes such a task holds an identical copy; strong again when the rows of the file are one unit (C_ONE_11)
       '00a986b0', '00a98740', '00b1b4d0',   # inline in their headers (FableWin.pdb): the default constructors of N3DPrimitive::CVertexShaderInputAnimated and CVertexShaderInputStatic lib_3d_primitive_2.hpp 486 and 475, the constructor of CEnginePrimitiveParticleDecalGroup engine_primitive.hpp 639 (C_ONE_16)
       '00b93eb0',   # NOT inline in retail: the constructor of CEngineSceneGrid is engine_scene_grid.cpp 208-211; pick-any only because CEngineSceneMap::ResizeLevels (0x00B94540, same .cpp file) has it in place in Fable.exe (0x00B94593-0x00B94602), so its object holds an identical copy; strong again when the two are one unit (C_ONE_16)
       '00456531', '00a16d50',   # ??1CFactionDef and ??0CNavQuadTreeMap: COMPGEN in the type records of Ego_r and FableWin (C_ONE_06)
       '00a2d090',   # ~CMeshBankStateBlock::CAnimationStateBlock: COMPGEN in Ego_r and FableWin (C_ONE_06)
       '0043f450', '004364c0',   # C_ONE_06B (2026-12-31): 0043f450 is CEnginePrimitiveHandle's copy constructor, compiler-generated (COMPGEN) in the type records of the PDBs, no source line; 004364c0 is CDisplayEngine::GetScreenFadeOutAlpha, inline in display_engine.hpp:119 (FableWin.pdb), expanded in Fable.exe at 004393a0
       '00493617',   # ??0CSubtitleRenderer::CEmbeddedHighlight(const &): COMPGEN in the type records of the PDBs, no source line (C_ONE_06B)
       '00a16d70',   # compiler-generated destructor of CNavQuadTreeMap (COMPGEN in Ego_r.pdb and FableWin.pdb), no source line; identical 61-byte copies in 00a155d0 00a17110 00a17390
       '00406880',   # NOT inline in retail (C_ONE_LEFT1): CUserProfileManager::GetDisplayModes is user_profile_manager.cpp 3450-3452; pick-any only because four functions of the same .cpp file have it in place in Fable.exe (0x00409548, 0x00409D8C, 0x0040A8B2, 0x0040C960), so their objects hold an identical copy; strong again when they are one unit
       '00698b20',   # NOT inline in retail (C_ONE_LEFT1): CGameCameraManager::PlayCameraSoundThroughObservedThing is game_camera_manager.cpp 158-160; pick-any only because 0x00698B50 of the same .cpp file has it in place in Fable.exe (0x00698C07-0x00698C18)
       '0070c0d0',   # NOT inline in retail (C_ONE_LEFT1): CAnimateThing::GetMeshBank is animate_thing.cpp 72-76; pick-any only because 0x0070D940 and 0x0070E520 of the same .cpp file have it in place in Fable.exe (0x0070DFD6 and 0x0070E54E for example)
       '00b7f0f0',   # inline in retail: CEngineWaterRenderer::SetupBackgroundShaderConstantsAndFog is engine_water_renderer_inline.hpp 588-615; RenderBackground 0x00B76BC0 has it in place and reads the same two static locals (C_ONE_LEFT1)
       '00af7b00',   # inline in retail: CParticle::ClearAll is particle.hpp 159-162, ~CDecal decal.hpp 30, CDecal::ClearAll decal.hpp 117-120 (C_ONE_LEFT1)
       '00ba9360', '00ba95d0', '00ba9830', '00ba9a70', '00ba9cb0',   # C_STRONG_2 mesh unit: inline functions of engine_primitive_manager_mesh_base_inline.hpp (FableWin.pdb lines 44-72, 78-107, 113-134, 139-155, 310-332), 2027-01-01
       '00b38890', '009d8ad0', '009d8b40',   # C_STRONG_2A: inline functions of engine_shadow_renderer2.hpp 86 and lib_shader_render_manager_inline.hpp 293-296, 302-305 (FableWin.pdb), 2027-01-01
       '00978790', '0097abf0',   # C_STRONG_2B: inline operator() of ai_state_group_creature_use_cover_base.hpp 88-120, a private copy in each of two .cpp files (FableWin.pdb 02c16bc0, 02c1f1d0), 2027-01-01
       '00c1b2a0', '00c1b6d0',   # C_STRONG_2C: bodies in the class (PKCDefaultFileManager.cpp); in Fable.exe they stand behind the ordinary functions of the file, which end at 00c1ac40, among the templates, 2027-01-01
       '00c1adb0',   # ~PKCMailbox<SFileRequest> (C_STRONG_2C): the compiler's own destructor of a class template, no reference to it in Fable.exe; the line is for its unwind row 012121e0, 2027-01-01
       '004c31e0', '004c3200', '009f9cd0',   # FableWin.pdb: in the class: lib_3d_mesh_object.hpp 26 and 27 (constructor, destructor), lib_render_target.hpp 20 (default constructor)
       '00550a70',   # FableWin.pdb: in the class, engine_primitive.hpp 1283 (CEnginePrimitive2DAnimatingMesh)
       '00550940',   # FableWin.pdb: in the class, engine_primitive.hpp 1256 (CEnginePrimitive2DStaticMesh)
       '00aecd70',   # FableWin.pdb: in the class, particle_emitter.hpp 122-139 (GetFadeAlpha)
       '00905330',   # compiler-made copy constructor: no lines in FableWin.pdb, in script_resource_object_scripted_thing.obj in both PDBs
       '00450ba0',   # ~CThingComponentSet: generated in both PDBs (COMPGEN, no source lines), equal copy in 0x00676BE0 (kit C_USED_4)
       '0041c0e0', '0041c260', '0090ba20', '007f3de0',   # CGraphicFrame::operator=, CGraphicInfoFrame::GetFrame, ~DatagrammPacket: in a header by the lines of FableWin.pdb; ~CLinearSpline: no lines, written by the compiler (kit C_NAMES2_1)
       '009a0880',   # CCharString::SetString(const char*, long): written in lib_char_string.cpp but inline; in Fable.exe it stands in the block of the inline functions 0x009A0080..0x009A08B0, behind all ordinary ones (kit C_NAMES2_1)
       '00765cc0',   # constructor with its body in tc_object_augmentations.hpp, line 16 (FableWin.pdb), C_NAMES2_2
       '0041c7e0',   # static member _S_minimum with its body in the class _Rb_tree_node_base of STLport 4.6 _tree.h; stands behind the ordinary functions of its object in Fable.exe, C_NAMES2_3
       '00df5c90', '00dfa020',   # constructor and Alloc of CQ_TraderConflictEvilScript stand in the class in the original: FableWin.pdb, register_scripts.obj, q_traderconflictevil.hpp line 2 (2027-01-02)
       '004aaee0',   # CScriptThing::MsgGetThingsKilled, inline at 0x00EF5272 (account C)
       '0083fbc0', '00841e90',   # kit B_LHNET_2: LHHttpHeaders::Reset, inline in 0x0083FF80 and 0x008405F0; the LAddress constructor, inline at 0x008F8A92 and 0x0090AF00
       '00af6690',   # CComponentInstance::operator=, inline in 0x00AF6D90, 0x00AF6E10 and 0x00AF6ED0 (kit B_ATEXIT_1)
       '00982db0',   # CThingFilter_IsCreatureType::operator(), inline at 0x00986E8A (kit E1_SHARED_1)
       '00c17ad0')   # ~PKCContainer_00c17b70, the same rule (kit NE3_MORPHABLE_1): only unwind funclets jump to it, its users store the table 0x012B2DB0 themselves
NAMES = {0: 'NONE', 1: 'NODUPLICATES', 2: 'ANY', 3: 'SAME_SIZE', 4: 'EXACT_MATCH', 5: 'ASSOCIATIVE', 6: 'LARGEST'}
def name(sel): return NAMES.get(sel, str(sel))
def read(d):
    """({address: (from, to, rule)}, errors) of the file in directory d, against the rows.txt beside it; no file is no line"""
    p = os.path.join(d, FILE)
    if not os.path.exists(p): return {}, []
    L = open(p, encoding='utf-8').read().splitlines(); out, bad = {}, []
    if not L or L[0].split('\t') != ['address', 'from', 'to', 'rule']: bad.append('%s: the header is not address, from, to, rule' % FILE)
    r = os.path.join(d, 'rows.txt'); rows = set(open(r, encoding='utf-8').read().split()) if os.path.exists(r) else set()
    for l in L[1:]:
        q = [x.strip() for x in l.split('\t')]
        if len(q) != 4 or not re.fullmatch(r'[0-9a-f]{8}', q[0]) or not q[3]: bad.append('%s: not a line of four filled columns: %s' % (FILE, l[:120])); continue
        if q[0] in out: bad.append('%s: two lines for %s' % (FILE, q[0]))
        if q[1:3] != ['NODUPLICATES', 'ANY']: bad.append('%s: %s: only NODUPLICATES to ANY can be stated, not %s to %s' % (FILE, q[0], q[1], q[2]))
        if q[0] not in MAY: bad.append('%s: %s is none of the rows the file may hold' % (FILE, q[0]))
        if q[0] not in rows: bad.append('%s: %s is no row of the kit (rows.txt)' % (FILE, q[0]))
        out[q[0]] = tuple(q[1:])
    return out, bad
def read_strong(d):
    """({address: reason}, errors) of TO_STRONG.tsv in directory d, against the rows.txt beside it; no file is no line"""
    p = os.path.join(d, STRONG)
    if not os.path.exists(p): return {}, []
    L = open(p, encoding='utf-8').read().splitlines(); out, bad = {}, []
    if not L or L[0].split('\t') != ['address', 'reason']: bad.append('%s: the header is not address, reason' % STRONG)
    r = os.path.join(d, 'rows.txt'); rows = set(open(r, encoding='utf-8').read().split()) if os.path.exists(r) else set()
    for l in L[1:]:
        q = [x.strip() for x in l.split('\t')]
        if len(q) != 2 or not re.fullmatch(r'[0-9a-f]{8}', q[0]) or not q[1]: bad.append('%s: not a line of two filled columns: %s' % (STRONG, l[:120])); continue
        if q[0] in out: bad.append('%s: two lines for %s' % (STRONG, q[0]))
        if q[0] not in rows: bad.append('%s: %s is no row of the kit (rows.txt)' % (STRONG, q[0]))
        out[q[0]] = q[1]
    return out, bad
def accept(d, row, a, b):
    """(line to print, '') when the selection change a -> b of the row is stated in the kit directory d, else ('', reason); a and b differ"""
    lines, bad = read(d)
    if bad: return '', bad[0]
    if row not in lines: return '', 'no line for %s in %s' % (row, FILE)
    f, t, rule = lines[row]
    if (name(a), name(b)) != (f, t): return '', '%s states %s -> %s for %s' % (FILE, f, t, row)
    return 'HOME_CHANGE %s %s -> %s (%s)' % (row, f, t, rule), ''
def selection(path, leaf):
    from leafeq_eh import defs
    from objeq_rename import coff, N
    secs, syms = coff(path); d = [y['sec'] for y in syms.values() if N(y['name']) == N(leaf) and y['sec'] > 0]
    if len(d) != 1: return None
    return defs(path).get(d[0], (0, 0))[0] if secs[d[0] - 1]['ch'] & 0x1000 else 0
def main(kit, measure, strongdef):
    lines, bad = read(kit); seen = set()
    for l in open(measure, encoding='utf-8').read().splitlines():
        q = l.split('\t')
        if len(q) != 5 or q[0] not in lines: continue
        seen.add(q[0]); f, t, rule = lines[q[0]]; a, b = (selection(p, x) if os.path.exists(p) else None for p, x in ((q[1], q[3]), (q[2], q[4])))
        if a is None or b is None: bad.append('%s: %s: its function is not found in the %s object' % (FILE, q[0], 'HEAD' if a is None else 'new')); continue
        if (name(a), name(b)) != (f, t): bad.append('%s: %s: stated %s -> %s, measured %s -> %s' % (FILE, q[0], f, t, name(a), name(b)))
        else: print('HOME_CHANGE %s %s -> %s, as measured (%s)' % (q[0], f, t, rule))
    bad += ['%s: %s: no objects to measure' % (FILE, a) for a in sorted(set(lines) - seen)]
    if lines and not os.path.exists(strongdef): bad.append('%s: no result of the strong-definition check' % FILE)
    elif lines:
        for l in open(strongdef, encoding='utf-8', errors='replace').read().splitlines():
            bad += ['%s: %s: the strong-definition check is not clean: %s' % (FILE, a, l[:200]) for a in lines if l.startswith('CLASH\t') and a in l.lower()]
    for x in bad: print(x)
    return 1 if bad else 0
def kind(leaf):
    """what makes a function pick-any by itself: 'template' (a template function, or a member of a class template or of a class inside one), 'deleting destructor', or ''"""
    if re.match(r'\?\?_[GE]', leaf): return 'deleting destructor'
    if leaf.startswith('??$'): return 'template'
    # the scope is what stands before the first @@ of the name; an argument type behind it does not count
    q = leaf[1:]; i = 0
    if q.startswith('?'): q = re.sub(r'^\?(_[0-9A-Z]|[0-9A-Z])', '', q)
    else: q = q.split('@', 1)[1] if '@' in q else ''
    return 'template' if q.startswith('?$') else ''
def report(kit, measure):
    """every selection change of the kit's rows, stated or not; a wrong HOME_CHANGE.tsv is stopped by main(), an unstated change between strong and pick-any here"""
    lines, _ = read(kit); strong, bad = read_strong(kit); used = set(); n = same = 0; out = []
    for l in open(measure, encoding='utf-8').read().splitlines():
        q = l.split('\t')
        if len(q) != 5: out.append('SELECTION_CHANGE unreadable line: %s' % l[:120]); continue
        try: a, b = (selection(p, x) if os.path.exists(p) else None for p, x in ((q[1], q[3]), (q[2], q[4])))
        except Exception as e: out.append('SELECTION_CHANGE %s not measured: %s: %s' % (q[0], type(e).__name__, str(e)[:120])); continue      # what cannot be measured never stops a landing
        if a is None or b is None: out.append('SELECTION_CHANGE %s not measured: its function is not found in the %s object' % (q[0], 'HEAD' if a is None else 'new')); continue
        n += 1
        if a == b: same += 1; continue
        k = kind(q[4]); no = 'NOT STATED (%s)' % (k or 'no template and no deleting destructor')
        if a == 2 and b in (0, 1):      # pick-any -> strong (a function in a section of its own or in the file's .text)
            if q[0] in strong: used.add(q[0]); said = 'stated in %s (%s)' % (STRONG, strong[q[0]])
            else: said = no; bad.append('%s: %s goes from pick-any to strong and has no line' % (STRONG, q[0]))
        elif q[0] in lines: said = 'stated in ' + FILE
        else:
            said = no
            if b == 2 and a in (0, 1) and not k and not q[4].startswith('_$E') and q[0] < FUNCLETS: bad.append('%s: %s goes from strong to pick-any and has no line' % (FILE, q[0]))
        out.append('SELECTION_CHANGE %s %s -> %s %s %s' % (q[0], name(a), name(b), said, q[4]))
    bad += ['%s: %s: no change from pick-any to strong was measured' % (STRONG, a) for a in sorted(set(strong) - used)]
    for x in out: print(x)
    print('SELECTION_CHANGE summary: %d rows measured, %d unchanged, %d changed, %d not measured' % (n, same, n - same, len(out) - (n - same)))
    for x in bad: print(x)
    return 1 if bad else 0
if __name__ == '__main__':
    if len(sys.argv) == 4 and sys.argv[1] == '--report': sys.exit(report(*sys.argv[2:4]))
    if len(sys.argv) != 4: sys.exit(__doc__)
    sys.exit(main(*sys.argv[1:4]))
