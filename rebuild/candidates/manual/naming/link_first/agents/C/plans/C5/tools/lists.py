#!/usr/bin/env python3
"""lists.py: the 211 input tables, their rows (tmp/ROWPLAN.tsv, claims of today), the families, and the texts for tables that need another account, a hand or a source"""
import collections, csv, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import slottab as ST, decl, claims
T = ST.T; O = os.path.dirname(T); L = ST.W + '/rebuild/candidates/manual/naming/link_first/agents/C/lists/'
rd = lambda f: list(csv.DictReader(open(f), delimiter='\t', quoting=csv.QUOTE_NONE))
TAB = [r for r in rd(L + 'TABLES.tsv') if r['part'] == 'engine']; PL = collections.defaultdict(list); [PL[r['table']].append(r) for r in rd(T + '/ROWPLAN.tsv')]
SL = collections.Counter(r['table'] for r in rd(L + 'SLOTS.tsv')); names = {r['table'] for r in TAB}; k = lambda s: '??_7' + s
OTH = {'C3DAnimation2@@6BC3DAnimationStats@@@': 'taken by B (RS3_early)', 'CEnginePrimitiveRenderer@@6BCEngineComponent@@@': 'taken by B; header claimed by B', 'CSoundBankLH@@6B@': 'taken by B',
 'CASoundBank@@6B@': 'taken by B; note: landed IsSoundEventValid 0x00A0BD20 / IsAtmos 0x00A0BD30, PDB ?IsCriteriaRegistered@CASoundBank@@UBE_NABVCCharString@@@Z / ?IsAtmosBank@CASoundBank@@UBE_NXZ: rename those rows first',
 'CChunkedFileChunk_Retail@@6B@': 'all five rows are B\'s: stand-in of CChunkedFileChunk; tools/fix_row.py renames and completes it', 'CChunkedFileRawDataChunk_Retail@@6B@': 'stand-in of CChunkedFileRawDataChunk', 'CChunkedFileSuperChunk_Retail@@6B@': 'stand-in of CChunkedFileSuperChunk',
 'CEngineInternalRepeatedStaticMeshNative@@6B@': 'stand-in of CEngineInternalPrimitiveRepeatedStaticMesh', 'CLocalDetailPrimitiveBase@@6B@': 'retail has 10 slots: the PDB methods Save, GetMemoryStats, BuildFromSourceMeshes do not exist in retail', 'CLocalDetailPrimitiveMesh@@6B@': 'as CLocalDetailPrimitiveBase',
 'CGenericVar@FableCons_009edfe0@@6B@': 'the namespace is a stand-in: global CGenericVar, five Init overloads (reverse order)', 'CMeshBankStateBlock@@6B@': 'row 00a2d650 is B\'s, 00a2d770 includes it', 'CParticleEmitter@NParticleEngine@@6B@': 'row 00af0380 is in B\'s plan K3_3A',
 'CEnginePrimitiveOcclusionGroupManager@@6B@': 'rows 00b33b50, 00b38780 are B\'s'}
sh = 'row {0}: use the class of the shared header in place of the stand-in ({1}); tools/fix_row.py renames CShaderBase / CPixelShader itself, CVertexShader stays because its header is in the unit already: delete the local model'
HAND = {'C3DMeshFilePartitionChunkRetail@@6B@': 'row 00ac29c0: delete the local C3DMeshFilePartitionChunkRetail and CChunkedFileChunk, use engine/C3DMeshFilePartitionChunk.h (already included) with its switch',
 'CASoundEmitter@@6B@': 'row 00aab980: delete the local model (v00), #include "engine/CASoundEmitter.h" (complete, 25 slots)', 'CSoundEmitterLH@@6B@': 'rows 00aac4f0 00aac530 00aac580 00aacea0: engine/CSoundEmitterLH.h with FABLE_RETAIL_VT_CSOUNDEMITTERLH and FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER in place of the local models',
 'CSoundManagerLH@@6B@': 'rows 00a3ede0 00a3ef00: engine/CSoundManagerLH.h with FABLE_RETAIL_VT_CSOUNDMANAGERLH in place of the local model; the 13 landed rows of the renames below disagree with the interface engine/CASoundManager.h',
 'CAllocator@@6B@': 'RTTI name is LHA::CAllocator: rows 00a3e290 (and the two below) to namespace LHA { class CAllocator { virtual ~CAllocator() {} + two pure virtuals } } (slots 1, 2 are _purecall); shared header engine/LHA_CAllocator.h (new) serves 00a3ef00 too',
 'CBBBSoundAllocator@@6B@': 'row 00a3ef00: declare the two overrides of LHA::CAllocator; ??_G 0x00A3F9C0 is ??_GCBBBSoundAllocator@@UAEPAXI@Z (slot 0 of this table only), landed as CAllocator\'s; slots 1, 2 = malloc / free wrappers 0x00A3F960 / 0x00A3F970',
 'CBBBSoundPhysicalAllocator@@6B@': 'as CBBBSoundAllocator: ??_G 0x00A3F9E0 is ??_GCBBBSoundPhysicalAllocator@@UAEPAXI@Z; slots 1, 2 = 0x00A3F990 / 0x00A3F9A0',
 'CFile@@6B@': 'RTTI name is LHA::CFile: row 00add0e0 to namespace LHA, four pure virtuals in front of the destructor (slots 0-3 _purecall, slot 4 ??_G 0x00ADD0E0); rows 00add1f0, 00add5f0 the same list',
 'CACompressor_Retail@@6B@': 'row 009c7060: delete the local *_Retail models, use the shared headers of CACompressor / CCompressorZlib', 'CCompressorZlib_Retail@@6B@': 'as CACompressor_Retail (same row)',
 'CShaderBaseNativeView@@6B@': sh.format('00bbf1c0', 'CShaderBase'), 'CPixelShaderNativeView@@6B@': sh.format('00bbf1c0', 'CPixelShader'), 'CVertexShaderNativeView@@6B@': sh.format('00bbf1c0', 'CVertexShader'), 'CShaderBase_Retail@@6B@': sh.format('00bc5420', 'CShaderBase'), 'CPixelShader_Retail@@6B@': sh.format('00bc5420', 'CPixelShader'), 'CVertexShader_Retail@@6B@': sh.format('00bc5420', 'CVertexShader'),
 'CVertexShaderConstructorView@@6B@': sh.format('00a63020', 'CVertexShader'), 'CEngineInternalRepeatedZSpriteNative@@6B@': 'row 00baba70: stand-in of CEngineInternalPrimitiveRepeatedZSprite; delete it, use the header\'s class with its switch', 'CEngineInternalPrimitiveRepeatedZSprite@@6B@': 'row 00baba70 (see the stand-in above) or 00baa820: base CEngineInternalPrimitiveOcclusionBase in place of a member-flattened CEngineInternalPrimitiveBase',
 'CDataBank@NGameText@@6BCBankFileAsync@@@': 'row 009c85a0: the bases CBankFileAsync and CResourceBank are local models without virtual functions: take both from the headers (block NGameText_CDataBank.h, table proven by probe)',
 'CParticleDataBank@NParticleEngine@@6BCBankFile@N_009d5f80@@@': 'row 00af1670: bases are CBankFileAsync, CResourceBank (stand-in namespace N_009d5f80 goes); block CParticleDataBank.h, table proven by probe but for slot 20 (0x00AF1200 landed as ?Hook@T@@QAEXHHHHHH@Z; both PDBs: ?PrepareDataForInclusion@CParticleDataBank@NParticleEngine@@MAEXKABV?$CArray@VCCharString@@@@KKAAVCDataOutputStream@@1@Z)', 'CParticleDataBank@NParticleEngine@@6BCBankFile@N_009d6490@@@': 'row 00af1600: as 00af1670',
 'CEngineDynamic3DResourceManager@@6B@': 'the class is the template CEngineDynamic3DResourceManager<CEngineDynamic3DResource<CVertexBufferWin32,3> >: rows 00bca0d0 00bca120 00bcbea0 00bcd7c0 have a plain class; the template model of 00bca4d0 (three virtual functions) belongs in one shared header',
 'CEngineEnvironment@@6B@': 'row 00b8cee0: base is CEngineComponent (header, switch FABLE_RETAIL_CENGINECOMPONENT), not CEnvironmentBase', 'CEngineStateBlocks@@6B@': 'row 00b28bc0: base is CEngineComponent, not CStateBlocksBase_00b59710',
 'CEngineInternalPrimitive2DStaticMesh@@6B@': 'row 00b9e8c0: base is CEngineInternalPrimitiveStaticMesh, the row has a flat StaticMeshBase', 'CEngineInternalPrimitiveMorphedStaticMesh@@6B@': 'row 00ba7820: bases CEngineInternalPrimitiveMeshBase / StaticMesh in place of a flat StaticMeshBase', 'CEngineInternalPrimitiveStaticMeshFromFile@@6B@': 'row 00ba7820: as MorphedStaticMesh',
 'CEngineInternalPrimitiveGroup@@6B@': 'row 00bc64f0: base chain CEnginePersistentPrimitiveBase + CIVCountedPointeeBase in place of the merged CEngineInternalPrimitiveBase', 'CPSCAttractor@NParticleEngine@@6B@': 'row 00b18020: CBase / CPSCBase are models without virtual functions: engine/CPSCBase.h',
 'CEngineVSConstantLayoutLightsBones@@6B@': 'row 00bdb260: base CEngineVSConstantLayoutLights has its vptr as a data member: give it CVertexShaderConstantLayout as base', 'CEngineVSConstantLayoutParticles@@6B@': 'row 00bdaff0: as LightsBones (script form keeps the bytes but not the table: tried)',
 'CMeshData@@6B@': 'rows 00a24a80 00a256f0 00a2aa80: the class is nested, C3DMeshInfo::CMeshData : CIVCountedPointeeBase (two slots)', 'CMemoryBlock@@6B@': 'rows 00a5c7e0 00a5c890: nest CMemoryBlock in CSimpleMemoryPool (as 00a5c670 has it)', 'CQuadTreeElement@@6B@': 'row 00bddfb0: nest CQuadTreeElement in CLocalDetailCacheMap; slots 1-3 RelocateData, CanRelocateData, Verify'}
OPEN = {}                                                    # CLAUDE.md 2026-11-25: a descriptive best guess where a name is found nowhere (coordinator, round 2): DESCRIPTIVE_NAMES.tsv
HAND.update({'CASoundReceiver@@6B@': 'row 00aacf40: engine/CASoundReceiver.h (new): destructor, then four pure virtuals SetPos, MovePos, SetOrientation, GetPos (retail slots 1-4 are _purecall); names of slots 1-4 descriptive (DESCRIPTIVE_NAMES.tsv)',
 'CSoundReceiverLH@@6B@': 'row 00aad020: base CASoundReceiver, the four overrides; respell 0x00AAD060 0x00AACF90 0x00AAD090 0x00AACFA0 (vfunc_1 .. vfunc_4) as DESCRIPTIVE_NAMES.tsv says',
 'CLHFileManager@@6B@': 'row 00a3ef00: base LHA::CFileManager (RTTI) with two pure CreateFile overloads (narrow declared first, VC7.1 reverses the pair: slot 0 wide 0x00AAB7D0, slot 1 narrow 0x00AAB7A0); respell CreateFile0 / CreateFile1 as DESCRIPTIVE_NAMES.tsv says',
 'CMemoryBlock@@6B@': 'rows 00a5c7e0 00a5c890: the table comes out right as it stands; the class should still be nested in CSimpleMemoryPool (as 00a5c670 has it), so that its name is the RTTI name',
 'CCompressedMemoryDataInputStream_Retail@@6B@': 'row 00996990: stand-in of CCompressedMemoryDataInputStream; the object holds no table of either name (measured), the class is only used for a member: delete the local model, take engine/CCompressedMemoryDataInputStream.h with its switch',
 'CPhysicsFacesSegmentLeaf_Retail@@6B@': 'row 00a87140: stand-in of the segment leaf class (4 slots wrong, function bytes kept): rename the class and take its base from the header; the switch alone does not reach the local copy',
 'CSuspendableProcessMicrothread@@6B@': 'row 00a44a40: C2512, the shared class has no default constructor and the row writes `new` without the entry function: declare it as the PDB has it; rows 00a44620 (B) and 00a44740 (A) are held',
 'CParticleUpdateParamCallback@@6B@': 'row 00af2330: the table is the template\'s, NParticleEngine::CParticleUpdateParamCallback<unsigned long,unsigned long>; the row has a flat stand-in: use engine/CParticleUpdateParamCallback.h',
 'CEnginePrimitiveManagerFlareSprites@@6B@': 'row 00bce160: local novtable CEnginePrimitiveManager without virtuals (5 of 13 slots, function bytes kept); 00bce070 has a flat base: take engine/CEnginePrimitiveManagerSprites.h with its switch in place of the local model'})
am = 'the row derives the class straight from CEngineInternalPrimitiveBase; CEngineInternalPrimitiveOcclusionBase and MeshBase (with data members) are missing: 33-35 slots, 13-14 wrong, function bytes kept. Take the chain from the headers and shrink the row\'s filler by the bases\' members'
for x, y in (('2DAnimatedMesh', '00bd94e0'), ('2DMorphedAnimatedMesh', '00bd9710'), ('AnimatedMeshFromFile', '00bd9830'), ('MorphedAnimatedMesh', '00bd9940')): HAND['CEngineInternalPrimitive%s@@6B@' % x] = 'row %s: ' % y + am
# corrections of round 2: both PDBs have LHA::CFileManager (CreateFileObject), LHA::CFile and LHA::CAllocator with method names
HAND['CLHFileManager@@6B@'] = 'row 00a3ef00: base LHA::CFileManager with two pure CreateFileObject overloads returning LHA::CFile* (narrow declared first, VC7.1 reverses the pair: slot 0 wide 0x00AAB7D0, slot 1 narrow 0x00AAB7A0); slot 0 is proven (both PDBs), the narrow overload is not in the PDBs: DESCRIPTIVE_NAMES.tsv'
HAND['CFile@@6B@'] += '; names (both PDBs): GetLength, BlockRead, GetBlockSize, DeleteMe'
HAND['CAllocator@@6B@'] += '; names of slots 1, 2 (both PDBs): Malloc, Free'
HAND['CSuspendableProcessMicrothread@@6B@'] = 'row 00a44a40: its helper writes `new` without arguments and the completed class has no such constructor (C2512); with a declared default constructor the object compiles but the own function grades DIFFER(52v44); rows 00a44620 (B) and 00a44740 (A) are held'
HAND['CEnginePrimitiveManagerFlareSprites@@6B@'] += '; A\'s proven text of 00bce160 edits other tables only (this one keeps 1 slot)'
PMANB = 'CEnginePrimitiveChangerManager CEnginePrimitiveGroupManager CEnginePrimitiveManager2DParticleGroup CEnginePrimitiveManagerDecal CEnginePrimitiveManagerLines CEnginePrimitiveManagerWeatherMask'.split()
for x in PMANB:
    OTH[x + '@@6B@'] = 'header engine/%s.h is B\'s (plan K1_20)' % x
for d in (OTH, HAND, OPEN):
    for x in d: assert k(x) in names, x
DO = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(T + '/batch.tsv')}   # row, form, grade, tables, note, OK | OKL | no
for v in PL.values():
    for r in v: r['held'] = claims.holder(r['row'])
def closes(a, t): return a in DO and DO[a][5] != 'no' and any(z.startswith(t + ' right') for z in DO[a][3].split('; '))
blk = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(T + '/BLOCKS.tsv')}; prob = {l.split('\t')[0]: l.split('\t')[2] for l in open(T + '/HDRPROBE_OV.tsv')}
FAM = [('CChunkedFileChunk', 'CHUNK'), ('CPSCBase', 'PSC'), ('CEngineInternalPrimitiveBase', 'IPRIM'), ('CEnginePrimitiveManager', 'PMAN'), ('CEngineComponent', 'COMP'), ('CEngineSimulationBase', 'CLOTH'), ('CBankFile', 'BANK'), ('CShaderBase', 'SHADER'), ('CVertexShaderConstantLayout', 'VSCONST'), ('CShaderLight', 'SHADER'), ('CDataStream', 'STREAM'), ('CIVCountedPointeeBase', 'RES'), ('CMovableResource', 'RES'), ('CMemoryAllocatorBase', 'POOL'), ('CNavigator', 'NAV'), ('CANavQuadTreeNode', 'NAV')]
def fam(t):
    c, b = ST.pdbclass(t); seen = set(); q = [c.split('::')[-1] if not decl.V(c) else c]; allb = set()
    if b: allb.add(b)
    while q:
        x = q.pop()
        if x in seen: continue
        seen.add(x); v = decl.V(x); allb.add(x.split('::')[-1])
        if v: q += [y[0] for y in v.rec(x)[0]]
    if 'Sound' in t or t[4:].split('@')[0] in ('CAllocator', 'CFile', 'CLHFileManager'): return 'SOUND'
    if 'Chunk' in c: return 'CHUNK'
    return next((g for r, g in FAM if r in allb), 'OTHER')
for t in names:                                              # account B's kit B_CHUNKTABLES_1 with A's research RS3_chunkedfile
    if fam(t) == 'CHUNK': HAND.pop(t[4:], None); OTH[t[4:]] = 'CHUNK family: B_CHUNKTABLES_1 (with RS3_chunkedfile)'
