# CXD_C10_EngineMapLeads_1

Base: 50f2b33e8d3595c979d7f0a34c7d8b736617eaa7

Decisions only. These addresses passed the preliminary decision check but stopped during the one permitted proof round. No staged source, fresh tracker moves or landing claims. The producer should check ownership and the complete set of binders again on the landing base.

The spellings and evidence are copied from the Codex MAP_LEADS tables. The PDB tiers P1 through P3 are accepted by PLAN6 section 4, and LIB uses vendor signatures. The tags cf, byt and vt mean donor references, bytes or shape, and a virtual table slot. The ref and ref1 tags use Ego_r reference propagation. The cdx family uses the retail symbol map. Reconcile shared headers and test models before attempting the port.

## Evidence and last proof result

- **00996990**  `??0CCompressedMemoryDataInputStream@@QAE@PBXKJ@Z`  
  symbol map P1: cf,cdxr. Route A stopped at compile (C2039 'reset' : is not a member of 'boost::scoped_ptr<T>', C3861 'ResetStream': identifier not found, even with argument-dependent lookup). Check 00996990.

- **00996a40**  `?OpenMemorySource@CCompressedMemoryDataInputStream@@QAEXPBXKJ@Z`  
  symbol map P1: cf,cdxr. Route A stopped at compile (C2248 'boost::scoped_ptr<T>::ptr' : cannot access private member declared in class 'boost::scoped_ptr<T>', C2039 'reset' : is not a member of 'boost::scoped…). Check 00996a40.

- **009c8bf0**  `?Close@CDataBank@NGameText@@UAEXXZ`  
  symbol map P1: vt. Route A stopped at virtual_slot_unproven. Check 009c8bf0.

- **009cb710**  `?GetLastModifiedTime@CDataBank@NGameText@@MAE?AVCDateAndTime@@ABVCCharString@@@Z`  
  symbol map P1: vt. Route A stopped at virtual_signature_mismatch. Check 009cb710.

- **009e9fb0**  `?IsActive@NProgressDisplay@@YI_NXZ`  
  symbol map P1: ref. Route A stopped at class_not_defined_under_prelude. Check 009e9fb0.

- **009eb2c0**  `?SetHelpBarString@CConsole@@AAEXXZ`  
  symbol map P1: cf,cdxr. Route A stopped at compile (C2039 'GetEntry' : is not a member of 'CConsoleCommandLine', C2440 'type cast' : cannot convert from 'const char [1]' to 'CCharString', C3861 'FindInput': i…). Check 009eb2c0.

- **009fdc20**  `?StopLoading@CFrameData@CGraphicInfoFrame@@QAE_NXZ`  
  symbol map P2: ref,cf,cdxr. Route R stopped at token_edit: no_single_self_spelling_at_head. Check 009fdc20, 009fe8e0.

- **00a07900**  `?Init@CRenderStateManager@@QAEXPAUIDirect3DDevice9@@@Z`  
  symbol map P1: cf,ref1,cdxr. Route A stopped at compile (C2027 use of undefined type 'CRenderStateManager_Methods', C2065 'StateStackSize' : undeclared identifier, C2065 'CurrentBookmarkMask' : undeclared identifi…). Check 00a07900.

- **00a0dfc0**  `?FrameUpdate@CJoystickPositionTracker@@QAEXABVCInputEvent@@@Z`  
  symbol map P1: ref. Route R stopped at tracker_move_not_predicted. Check 00a0dfc0.

- **00a90fc0**  `?ConvertAnimatedVBFormat@C3DPrimitive2@@CIXPBXKPAXKKABVCVertexCompressionParams@@@Z`  
  symbol map P1: cf,ref1. Route A stopped at compile (C2065 'CVertexShaderInputAnimated' : undeclared identifier, C2146 syntax error : missing ',' before identifier 'first', C3861 'first': identifier not found,…). Check 00a90fc0.

- **00af3d90**  `?PeekEmitterEndTransform@CParticleSystem@NParticleEngine@@ABEABVCMatrix3x4@@XZ`  
  symbol map P1: ref. Route A stopped at compile (C2440 'return' : cannot convert from 'const NParticleEngine::CParticleEmitter *const ' to 'const CMatrix3x4 &'). Check 00af3d90, 00b05b10.

- **00afe480**  `?GetGUIName@CPSCRenderSprite@NParticleEngine@@UBE?AVCCharString@@XZ`  
  symbol map P1: vt,cdx. Route A stopped at compile (C2027 use of undefined type 'CCharString', C2079 'NParticleEngine::CPSCRenderSprite::GetGUIName' uses undefined class 'CCharString', C2514 'CCharString' : c…). Check 00afe480.

- **00b1ae40**  `?GetGUIName@CPSCLight@NParticleEngine@@UBE?AVCCharString@@XZ`  
  symbol map P1: vt,cdx. Route A stopped at compile (C2027 use of undefined type 'CCharString', C2079 'NParticleEngine::CPSCLight::GetGUIName' uses undefined class 'CCharString', C2514 'CCharString' : class ha…). Check 00b1ae40.

- **00b1ffc0**  `??1CPSCDecalRenderer@NParticleEngine@@UAE@XZ`  
  symbol map P1: ref. Route R stopped at token_edit: no_single_self_spelling_at_head. Check 00b1ffa0, 00b1ffc0.

- **00b20b10**  `?WriteBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QBEXAAVCDataOutputStream@@@Z`  
  symbol map P1: cf,cdxr. Route R stopped at token_edit: not_a_token_respell (prefix, scope depth or signature d. Check 00b20b10.

- **00b2afd0**  `?UpdateResourceSize@CCompositeSurfaceCache@@QAEXXZ`  
  symbol map P2: byt,cf,cdxr. Route A stopped at compile (C2039 'Sizeof' : is not a member of 'CGraphicFrameData', C3861 'SetResourceSize': identifier not found, even with argument-dependent lookup). Check 00b2afd0.

- **00b2b120**  `?ReleaseTexture@CCompositeSurfaceCache@@UAEXXZ`  
  symbol map P1: cf,cdxr,refx. Route A stopped at compile (C2248 'CGraphicFrameData::Width' : cannot access private member declared in class 'CGraphicFrameData', C2248 'CGraphicFrameData::Height' : cannot access pri…). Check 00b2b120.

- **00b31fe0**  `?UpdateRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z`  
  symbol map P1: ref. Route A stopped at parameter_count. Check 00b31fe0.

- **00b32000**  `?UpdateRepeatedZSprite@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z`  
  symbol map P1: ref. Route A stopped at parameter_count. Check 00b32000, 00bfa8a0.

- **00b32ff0**  `?AddRepeatedZSprite@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z`  
  symbol map P1: ref. Route A stopped at compile (C2653 'NEnginePrimitiveManagerRepeatedZSprites' : is not a class or namespace name, C2143 syntax error : missing ',' before 'const', C2061 syntax error : id…). Check 00b32ff0.

- **00b61690**  `?ShowGlowTexture@CEngineScreenEffectGlowRenderer@@AAEXXZ`  
  symbol map P1: cf. Route A stopped at compile (C2143 syntax error : missing ',' before '*', C2501 'GPRenderManager' : missing storage-class or type specifiers, C2065 'CRenderStateScopedCaptureBlock' : un…). Check 00b61690.

- **00b6d600**  `?UninitialiseDynamicTextures@CEngineWaterRenderer@@AAEXXZ`  
  symbol map P2: byt,cf. Route A stopped at compile (C2143 syntax error : missing ',' before '*', C2501 'GPResourceManager' : missing storage-class or type specifiers, C2227 left of '->GetGPUScratchBufferTextu…). Check 00b6d600.

- **00b88bc0**  `?ShowDisplacementTexture@CEngineScreenEffectDisplacementRenderer@@AAEXXZ`  
  symbol map P1: cf,ref1. Route A stopped at compile (C2143 syntax error : missing ',' before '*', C2501 'GPRenderManager' : missing storage-class or type specifiers, C2065 'CRenderStateScopedCaptureBlock' : un…). Check 00b88bc0.

- **00baba70**  `?AddRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSprites@@QAE?AVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z`  
  symbol map P1: cf,cdxr. Route A stopped at compile (C2653 'NEnginePrimitiveManagerRepeatedZSprites' : is not a class or namespace name, C2143 syntax error : missing ',' before 'const', C2027 use of undefined …). Check 00baba70.

- **00bdc4f0**  `?CloseStaticMap@CEngineLandscapeMap@@QAEXXZ`  
  symbol map P2: byt,cf. Route A stopped at compile (C2039 'Clear' : is not a member of 'CEngineLandscapeMap'). Check 00bdc4f0.

- **00bdd8e0**  `?OnPostRelocation@CObjectTypeCollection@CLocalDetailCacheMap@@QAEXXZ`  
  symbol map P1: cf,ref1,cdxr. Route R stopped at token_edit: not_a_token_respell (prefix, scope depth or signature d. Check 00bdd8e0.

- **00bf6d50**  `?IsBackgroundAtFullDetailInArea@CLandscapeBackgroundTreeNode@@QAE_NJJJJ@Z`  
  symbol map P1: ref,cdxr. Route R stopped at token_edit: no_single_self_spelling_at_head. Check 00bdc150, 00bf6d50.

- **00bfc2e0**  `??0CPatchTesselationEdgeStrip@@QAE@JJ_NPAVCMovableResource@@@Z`  
  symbol map P1: cf,cdxr. Route A stopped at compile (C2039 'Resize' : is not a member of 'CEdgeStipVertexArray<T>', C2039 'Resize' : is not a member of 'CEdgeStipVertexArray<T>', C2039 'Resize' : is not a memb…). Check 00bfc2e0.

- **00caa790**  `??1CBaseMediaFilter@@UAE@XZ`  
  symbol map LIB: lib. Route R stopped at the object and leaf comparisons. The object comparison covered one mapping, six sections and nine symbols. Resolve its unwind at 01216de0 with the parent. Check 00caa790.

- **00cb1e50**  `?Set@CMediaType@@QAEJABU_AMMediaType@@@Z`  
  symbol map LIB: lib,prop. Route A stopped at compile (C2653 'CMediaType' : is not a class or namespace name, C2673 'Set' : global functions do not have 'this' pointers, C2673 'Set' : global functions do not hav…). Check 00cb1e50, 00cb2020.

The proof exclusions in LEFT.tsv preserve the failed attempts. Their proposed spellings remain in DECISIONS.tsv for producer review. There are no staged changes or verified moves for those addresses.
