import re
_t=lambda r:open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_R3HDR_0/src/%s.cpp'%r).read()
def _ln(r,s):
    l=[x for x in _t(r).split('\n') if s in x]; return l[0] if l else s
C=[
('0064dae0',"the list's push_front(const CChangeText&) @","the list's push_back(const CChangeText&) @"),
('0064dae0','two whole push_front statements','two whole push_back statements'),
('006e8400','''// CAIStateGroup_MeleeCombatNearbyBase::UpdateCurrentAction(CThingCreatureBase*) -- the static form of the
// creature-finish helper: finish the given creature's action once it is free to do so.
''','''// CCombatManager::UpdateCurrentAction(CThingCreatureBase*) -- finish the given creature's action once it is free to do so
'''),
('006e8400','''The manifest module label is propagated from the 0x0093D140 body
// (same logic on PBrain->Creature); this copy takes the creature as its only argument and pops it itself,
// so it is a static member compiled __stdcall (no sibling jump: the callee cannot pop the caller's slot).
''','''The body 0x0093D140 has the same logic on
// PBrain->Creature. This member does not use its object; it pops the creature, its only argument, so the call is no sibling jump.
// Name: descriptive, in no PDB. The only caller, the member 0x006EABB0 of CCombatManager, passes its own object in ecx.
'''),
('007d8e20',";                                                                  // 0x004BFFC0; NF296: PDB name, was ClearMeshEffect_004bffc0",";                                                                  // 0x004BFFC0"),
('009eb220',"//   Catalog label \"StringMap_FindLowerBoundAndToLower\" is wrong.",None),
('009eb220',"// Callees: CCharString::ToLower 0x0099ED10","// Callees: CCharString::GetAsLowerCase 0x0099ED10"),
('009eb220',"the input map's find\n//   0x009EED20 (iterator in eax)","the input map's _M_find\n//   0x009EED20 (iterator in eax)"),
('009eb220',"""// Shape: the same inline FindInput wrapper as the landed CConsole::RunCommandLine 0x009EB430 (a direct
//   RegisteredConsoleInputs.find(...) hoists `lea esi,[ecx+40h]` above the ToLower call); end() is the header pointer.
""","""// Shape: RegisteredConsoleInputs.find(...) with an iterator local; end() is the header pointer.
"""),
('009eb2c0',"CParsedItem accessors 0x009B9880 / 0x009B9870 (both `lea eax,[ecx+8]`, labelled\n//          CModeBlock::GetAnimFilter);","CParsedItem::GetString 0x009B9880 and GetSymbol 0x009B9870 (both `lea eax,[ecx+8]`);"),
('009eb2c0',"0x009EB220 (labelled\n//          StringMap_FindLowerBoundAndToLower);","0x009EB220;"),
('009eb430',"dtor 0x0099EAE0, ToLower 0x0099ED10","dtor 0x0099EAE0, GetAsLowerCase 0x0099ED10"),
('009eb430',"the input map's find 0x009EED20","the input map's _M_find 0x009EED20"),
('009eb430',"looked up through a ToLower temporary","looked up through a GetAsLowerCase temporary"),
('0089aff0',"-- for a live thing with interface 0x30, forward the ability to that component","-- gives the ability as block percentage chance to the combat component of a live thing"),
('0089aff0',"holding interface 0x30 (bit 16 of","holding the combat interface TCI_COMBAT, 0x30 (bit 16 of"),
('0089aff0',"// gets 0x00734210(ability, true). No IsValid call.","// gets CTCCombat::SetBlockPercentageChance 0x00734210 (Ego_r.pdb 0x0074B7A0, FableWin.pdb 0x02503D10) with weapon class 1. No IsValid call."),
('0089aff0',"""/ 0x0089D8B0 rows. The interface-0x30 component class and the callee name
// (0x00734210, walks a std::map at +0x70) are not confirmed.""","/ 0x0089D8B0 rows."),
('00b20b10','CSplinePosParamData::WriteToFile(','CSplinePosParamData::WriteBinary('),
('00b20b10','The manifest label (C3DMeshFileUniqueVerticesChunk::WriteToFile) is propagated from a similar body; this one\n// takes','It takes'),
('00b20b60','CSimVoice\'s. Named by address and effect.','CSimVoice\'s. Name: Ego_r.pdb and FableWin.pdb ?Copy@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXABV123@@Z.'),
('00b21630','''@ 0x00B20630
//          (manifest label correct); CSplinePosParamData::WriteBinary @ 0x00B20B10 (manifest label
//          "C3DMeshFileUniqueVerticesChunk::WriteToFile" is propagated);''','''@ 0x00B20630;
//          CSplinePosParamData::WriteBinary @ 0x00B20B10;'''),
('00bdd930','CObjectCacheGroupOwner_00bdd930::RenderUpdateGroups(CEngineCamera* camera,','CLocalDetailCacheMap::CObjectCacheGroupCollection::RenderUpdate(const CEngineCamera& camera,'),
('00bdda80','CObjectCacheGroupCollection::RenderUpdateGroups 0x00BDD930 (landed)','CObjectCacheGroupCollection::RenderUpdate 0x00BDD930'),
('00bdd930','CObjectCacheGroupCollection::RenderUpdate(CEngineCamera*, float, float, unsigned long, float) @ 0x00BDD860 (on each group)','CObjectTypeCollection::RenderUpdate(const CEngineCamera&, float, float, unsigned long, float) @ 0x00BDD860 (on each group)'),
('00bdd930','pops the five arguments. The chunk label (CEngineLandscapePatch::DeleteForegroundVertexBuffers)\n// is propagated; the owner is modelled locally.','pops the five arguments.'),
]
