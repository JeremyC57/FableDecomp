#!/usr/bin/env python3
# qm2_kit.py : write the S1_QM2 kit from agent B's worktree edits (run from the worktree root; every modified file is staged as a replace).
# Hand-assembled because respell_batch's build stops on a header includer that does not prove by objeq (0x004B43D0: a class-model change
# on a non-self row; the gate proves it with LEAFEQ, step 7d) or carries a NEQ copy the gate excuses only through PK_DEBT (0x004AFDD0).
import os, hashlib, subprocess
S = os.environ['S']; K = S + '/p4b/kits/S1_QM2'; ADV = 'rebuild/candidates/manual/pending/2026-12-15_plan3/S1_QM2'
os.makedirs(K + '/stage', exist_ok=True); os.makedirs(K + '/logs', exist_ok=True)
sha = lambda b: hashlib.sha1(b).hexdigest()
files = [l[3:] for l in subprocess.run(['git', 'status', '--porcelain'], capture_output=True, text=True).stdout.splitlines() if l.startswith(' M ')]
assert len(files) == 5, files
rows = []
for p in files:
    b = open(p, 'rb').read(); h = subprocess.run(['git', 'show', 'HEAD:' + p], capture_output=True).stdout
    d = f'{K}/stage/{p}'; os.makedirs(os.path.dirname(d), exist_ok=True); open(d, 'wb').write(b)
    rows.append((p, sha(b), str(b.count(b'\n') + (0 if b.endswith(b'\n') else 1)), f'{ADV}/stage/{p}', 'replace', sha(h)))
W = lambda fn, hdr, rs: open(f'{K}/{fn}', 'w').write(hdr + ''.join('\t'.join(r) + '\n' for r in rs))
W('FILES.tsv', 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n', rows)
DQ = '?DeactivateQuest@CQuestManager@@QAEXABVCCharString@@K@Z'; CMP = ('?Compare_00411570@@YIJPBD0@Z', '?Compare@?$CBasicString@D@@KIJPBD0@Z')
SQ_O = '?SetQuestWorldMapOffset@CQuestManagerRetail@@QAEXABVCCharString@@ABVC2DCoordI@@@Z'; SQ = '?SetQuestWorldMapOffset@CQuestManager@@QAEXABVCCharString@@ABVC2DCoordI@@@Z'
GR_O = '?GetRegisteredQuestFromIndex@CQuestManager_Retail@@QAEPAVCCharString@@J@Z'; GR = '?GetRegisteredQuestFromIndex@CQuestManager@@QBEABVCCharString@@J@Z'
IA_O = '?ContainsMember@CGroupList_004afdd0@@QAE_NUSMemberEntry_004afdd0@@@Z'; IA = '?IsActiveQuestInRegion@CQuestManager@@QBE_NABVCRegion@@@Z'
FQ = '?FindQuestsForActiveRegion@CTCInventoryMap@@AAEXXZ'
DPo = '?DeactivateQuest@CQuestManager@@QAEXV?$CCountedPointer@UCActiveQuest@@@@K@Z'; DPn = '?DeactivateQuest@CQuestManager@@AAEXV?$CCountedPointer@VCActiveQuest@CQuestManager@@@@K@Z'
EQo = '?g_EmptyQuestName@@3VCCharString@@A'; EQn = '?NullString@CCharString@@2V1@A'
FFo = '?Find_004b74e0@@YIPAUSMemberEntry_004afdd0@@PAU1@0ABU1@ABUrandom_access_iterator_tag_004afdd0@@@Z'
FFn = '??$__find@PBQBVCRegion@@PBV1@@std@@YIPBQBVCRegion@@PBQBV1@0ABQBV1@ABUrandom_access_iterator_tag@0@@Z'
CRo = '?ContainsRegion@CActiveQuest@@QBE_NABVCRegion@@@Z'; CRn = '?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z'
W('OWNERS.tsv', 'address\tleaf\n', [('004b43d0', DQ), ('004af6d0', SQ), ('004af3c0', GR), ('005fd0f0', FQ)])
W('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', [
    ('004b43d0', DQ, DQ, DPo, DPn), ('004b43d0', DQ, DQ) + CMP,
    ('004af6d0', SQ_O, SQ) + CMP, ('004af3c0', GR_O, GR, EQo, EQn), ('005fd0f0', FQ, FQ, CRo, CRn)])
W('SELF_SYMBOLS.tsv', '', [('004af6d0', SQ, 'RELOCATION_MATCH', SQ), ('004af3c0', GR, 'RELOCATION_MATCH', GR)])
W('RENAMED.tsv', 'old_symbol\ttarget\n', [(SQ_O, '004af6d0'), (GR_O, '004af3c0')])
note = 'S1_QM2: the only binder was respelt onto engine/CQuestManager.h'
W('TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote\n', [
    ('delete', DPo, '004b3a20', '004b43d0', note + ' (0x004B43D0 binds the PDB private overload)'),
    ('delete', EQo, '013bd804', '004af3c0', note + ' (0x004AF3C0 returns CCharString::NullString)'),
    ('delete', CRo, '004afd80', '005fd0f0', 'S1_QM2: 0x005FD0F0 nests its local CActiveQuest model in CQuestManager and binds the PDB spelling')])
W('PK_DEBT.tsv', 'address\tsymbol\temitter\n', [])
open(f'{K}/HDR_AS_HEAD.txt', 'w').write('005fd0f0\n')
empty = {'BOUNDS.tsv': 'start\tlength\tname\tevidence\n', 'CATALOG_EDITS.tsv': 'address\tfield\told\tnew\n', 'DESCRIPTIVE.tsv': 'action\taddress\tsymbol\tbasis\tnote\n',
         'GAPS.tsv': 'host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes\n', 'LABELS.tsv': 'address\tname\tevidence\n',
         'LEFT.tsv': 'owner\ttarget\tX\tP\treason\n', 'MANIFEST_RELABEL.tsv': 'address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n',
         'NEW_ROWS.tsv': 'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n', 'RENAME.tsv': '', 'RESIDUAL_OK.tsv': 'symbol\treason\n',
         'T3_ADD.tsv': 'source\taddress\tunit\treason\n', 'VT_ACCEPT.tsv': 'address\tverdict\n', 'ORACLE_EDITS.tsv': 'address\tfield\told\tnew\n', 'OPTION_S.tsv': 'thin\tparent\n',
         'BOOK_EXTRA.txt': '', 'DEFINERS.txt': '', 'OWNER_DEFINERS.txt': '', 'ROWS.txt': '', 'rows.txt': '', 'EXPECTED_MOVES.tsv': 'address\tfrom\tto\n'}
for f, h in empty.items():
    if not os.path.exists(f'{K}/{f}'): open(f'{K}/{f}', 'w').write(h)
open(f'{K}/land_check.sh', 'w').write(open('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh').read())
print(len(rows), 'files')
