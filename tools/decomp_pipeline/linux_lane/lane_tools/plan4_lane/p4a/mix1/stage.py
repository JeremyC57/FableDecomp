#!/usr/bin/env python3
# stage.py WT KD : write the P4A_MIX1 kit into KD from mix1/new (run with WT = a clean worktree for the HEAD sha1s)
import hashlib, os, shutil, subprocess, sys
WT, KD = sys.argv[1:3]; KIT = 'P4A_MIX1'; M = os.path.dirname(os.path.abspath(__file__)); NEW = M + '/new'
ADV = 'rebuild/candidates/manual/pending/2026-12-15_plan3/' + KIT
sha = lambda b: hashlib.sha1(b).hexdigest()
def headsha(p): return subprocess.run(['git', '-C', WT, 'rev-parse', 'HEAD:' + p], capture_output=True, text=True).stdout.strip()
# git blob sha != plain sha1; land_check compares the file sha1, so hash the HEAD file bytes
def hsha(p): return sha(open(os.path.join(WT, p), 'rb').read())
SRC = {'0098c390': '00/98/CShaderConstantRange_scalardeletingdestructor_0098c390.cpp',
       '00bdf740': '00/bd/CLocalDetailObjectCollectionType_scalardeletingdestructor_00bdf740.cpp',
       '00bdd6b0': '00/bd/CLocalDetailObjectCollectionType_CLocalDetailObjectCollectionType_00bdd6b0.cpp',
       '0069e1d0': '00/69/CGameCameraManager_GetCameraManager_0069e1d0.cpp',
       '0069e1e0': '00/69/CGameCameraManager_GetCameraManager_0069e1e0.cpp',
       '006970b0': '00/69/CAIGameCameraBase_GetCameraManager_006970b0.cpp',
       '006970c0': '00/69/CAIGameCameraBase_GetCameraManager_006970c0.cpp',
       '00b28b60': '00/b2/CIEngine_PeekGlobalAmbientColour_00b28b60.cpp',
       '00ba8070': '00/ba/CEngineInternalPrimitiveMeshBase_GetMeshEffect_00ba8070.cpp'}
OLD = {'0098c390': '?ScalarDeletingDestructor@CShaderConstantRange@@QAEPAXI@Z',
       '00bdf740': '?ScalarDeletingDestructor@CLocalDetailObjectCollectionType@@QAEPAXI@Z',
       '00bdd6b0': '??0CLocalDetailObjectCollectionType@@QAE@XZ',
       '0069e1d0': '?GetCameraManager@CGameCameraManager@@QAE_NPAPAX@Z',
       '0069e1e0': '?GetCameraManager@CGameCameraManager@@QAE_NPAPAX@Z',
       '006970b0': '?CAIGameCameraBase_GetCameraManager@@YI_NPAXHH@Z',
       '006970c0': '?CAIGameCameraBase_GetCameraManager@@YI_NPAXHH@Z',
       '00b28b60': '?PeekGlobalAmbientColour@CIEngine@@QAE?AUCRGBAColour_00b28b60@@XZ',
       '00ba8070': '?GetMeshEffect@CEngineInternalPrimitiveMeshBase@@QAE_NAAUCIVCountedPointer@@@Z'}
NEWL = {'0098c390': '??_GCShaderConstantRange@@UAEPAXI@Z',
        '00bdf740': '??_GCLocalDetailObjectCollectionType@@UAEPAXI@Z',
        '00bdd6b0': '??0CLocalDetailObjectCollectionType@@QAE@XZ',
        '0069e1d0': '?GetCameraManager@CGameCameraManager@@UBE_NPAPBV1@@Z',
        '0069e1e0': '?GetCameraManager@CGameCameraManager@@UAE_NPAPAV1@@Z',
        '006970b0': '?GetCameraManager@CAIGameCameraBase@@UBE_NPAPBVCGameCameraManager@@@Z',
        '006970c0': '?GetCameraManager@CAIGameCameraBase@@UAE_NPAPAVCGameCameraManager@@@Z',
        '00b28b60': '?PeekGlobalAmbientColour@CIEngine@@UBE?BVCRGBFloatColour@@XZ',
        '00ba8070': '?GetMeshEffect@CEngineInternalPrimitiveMeshBase@@UBE_NAAV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z'}
GRADE = {'0098c390': 'RELOCATION_MATCH', '00bdf740': 'RELOCATION_MATCH'}
MAP = {'0098c390': ('?Dtor@CShaderConstantRange@@QAEXXZ', '??1CBaseClass@@UAE@XZ'),
       '00bdf740': ('?Dtor@CLocalDetailObjectCollectionType@@QAEXXZ', '??1CBaseClassNonCopyable@@MAE@XZ')}
files = [('rebuild/src/compiled/' + p, NEW + '/' + os.path.basename(p)) for p in SRC.values()]
files += [('rebuild/tests/00/69/CAIGameCameraBase_GetCameraManager_%s_test.cpp' % a, NEW + '/tests/CAIGameCameraBase_GetCameraManager_%s_test.cpp' % a) for a in ('006970b0', '006970c0')]
files += [('rebuild/include/engine/CEngineInternalPrimitiveMeshBase.h', NEW + '/CEngineInternalPrimitiveMeshBase.h')]
if os.path.isdir(KD + '/stage'): shutil.rmtree(KD + '/stage')
os.makedirs(KD + '/logs', exist_ok=True)
rows = []
for p, src in files:
    data = open(src, 'rb').read(); dst = os.path.join(KD, 'stage', p); os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(data)
    rows.append((p, sha(data), str(data.count(b'\n') + (0 if data.endswith(b'\n') else 1)), ADV + '/stage/' + p, 'replace', hsha(p)))
def W(fn, hdr, rs): open(os.path.join(KD, fn), 'w').write(hdr + ''.join('\t'.join(r) + '\n' for r in rs))
A = list(SRC)
W('FILES.tsv', 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n', rows)
W('OWNERS.tsv', 'address\tleaf\n', [(a, NEWL[a]) for a in A])
W('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', [(a, OLD[a], NEWL[a]) + MAP.get(a, ('', '')) for a in A])
W('SELF_SYMBOLS.tsv', '', [(a, NEWL[a], GRADE.get(a, 'MATCH'), NEWL[a]) for a in A if OLD[a] != NEWL[a]])
W('OPTION_S.tsv', 'thin\tparent\n', [('0098c390', '00987d50'), ('00bdf740', '00bdd6b0')])
W('TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote\n', [
  ('add', '??_GCShaderConstantRange@@UAEPAXI@Z', '0098c390', '00987d50', KIT + ': the RTTI deleting destructor, bound by the vftable 0x0129A04C that 0x00987D50 stores and emits (slot 0)'),
  ('add', '??_GCLocalDetailObjectCollectionType@@UAEPAXI@Z', '00bdf740', '00bdd6b0', KIT + ': the RTTI deleting destructor, bound by the vftable 0x012A7D94 that 0x00BDD6B0 stores and emits (slot 0)')])
open(KD + '/rows.txt', 'w').write(''.join(a + '\n' for a in A))
for fn, h in (('BOUNDS.tsv', 'start\tlength\tname\tevidence\n'), ('DESCRIPTIVE.tsv', 'action\taddress\tsymbol\tbasis\tnote\n'),
              ('GAPS.tsv', 'host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes\n'), ('LABELS.tsv', 'address\tname\tevidence\n'),
              ('NEW_ROWS.tsv', 'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n'),
              ('PK_DEBT.tsv', 'address\tsymbol\temitter\n'), ('CATALOG_EDITS.tsv', 'address\tfield\told\tnew\n'), ('ORACLE_EDITS.tsv', 'address\tfield\told\tnew\n'),
              ('MANIFEST_RELABEL.tsv', 'address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'), ('VT_ACCEPT.tsv', 'address\tverdict\n'),
              ('RENAMED.tsv', 'old_symbol\ttarget\n'), ('RESIDUAL_OK.tsv', 'symbol\treason\n'), ('T3_ADD.tsv', 'source\taddress\tunit\treason\n')):
    open(os.path.join(KD, fn), 'w').write(h)
for fn in ('DEFINERS.txt', 'ROWS.txt', 'BOOK_EXTRA.txt', 'HDR_AS_HEAD.txt', 'OWNER_DEFINERS.txt', 'RENAME.tsv', 'NOHOME_BOOK.tsv', 'CATALOG_REINDENT.txt'):
    open(os.path.join(KD, fn), 'w').write('')
if not os.path.exists(KD + '/EXPECTED_MOVES.tsv'): open(KD + '/EXPECTED_MOVES.tsv', 'w').write('address\tfrom\tto\n')
shutil.copy(WT + '/' + 'rebuild/candidates/manual/pending/2026-12-15_plan3/P4A_E3E/land_check.sh', KD + '/land_check.sh')
print('staged', len(rows), 'files,', len(A), 'owners')
