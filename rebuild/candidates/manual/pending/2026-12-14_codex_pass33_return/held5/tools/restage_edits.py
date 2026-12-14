# restage_edits.py <codex33 extract> <replayed include tree> <stage dir> : the text edits this review made on top of Codex's staged files (see restage.sh).
import sys, os, json, shutil
X, INC, H = sys.argv[1:4]
def rd(p): return open(p, encoding='utf-8', newline='').read()
def wr(p, s): open(p, 'w', encoding='utf-8', newline='').write(s)
# headunit63: owner comment
p = H + '/headunit63/rebuild/src/compiled/00/75/CTCLook_SetHeadLooking_00752b00.cpp'; s = rd(p)
wr(p, s.replace('// Flags: /O2 /Oy /W3\n', '// Flags: /O2 /Oy /W3\n// Option S owner (tc_look.obj): 0x00751FC0 IsWithinYZHeadRange, 0x00752B00 SetHeadLooking, in retail address order.\n', 1))
# deedunit63: the owner loses its test-only FABLE_TEST_TRESPASSER_DECLARATIONS guard; the two tests carry the owner's defines and includes instead
D = H + '/deedunit63/rebuild'; op = D + '/src/compiled/00/7b/CTCTrespasser_FrameUpdate_007bb1f0.cpp'; s = rd(op)
g = '#ifndef FABLE_TEST_TRESPASSER_DECLARATIONS\n'; i = s.index(g); pro = s[:i]; body = s[i + len(g):]
assert body.rstrip().endswith('#endif'); body = body.rstrip()[:-len('#endif')].rstrip() + '\n'
lines = pro.split('\n'); first = lines[0]; assert first.startswith('#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29')
rest = [l for l in lines[1:] if not l.startswith('// Flags:') and not l.startswith('// Leaf:')]
wr(op, '// Flags: /O2 /Oy /W3\n// Leaf: ?FrameUpdate@CTCTrespasser@@UAEXXZ\n// Option S owner (tc_trespasser.obj): 0x007BADD0 GetDeedType, 0x007BB1F0 FrameUpdate, in retail address order.\n' + first + '\n' + '\n'.join(rest) + body)
prolog = [l for l in ([first] + rest) if l.strip()]
for t in ('CTCTrespasser_GetDeedType_007badd0_test.cpp', 'CTCTrespasser_FrameUpdate_007bb1f0_test.cpp'):
    p = D + '/tests/00/7b/' + t; x = rd(p); old = '#include "../src/compiled/00/7b/CTCTrespasser_FrameUpdate_007bb1f0.cpp"\n'; assert x.count(old) == 1
    wr(p, x.replace(old, "// The owner row's defines and includes (declarations only; the bodies come from the row object).\n" + '\n'.join(prolog) + '\n'))
# deedunit63: the 0x00700780 companion test prints the catalog pass marker
p = D + '/tests/00/70/COpinionReactionManager_AttachOpinionSource_00700780_test.cpp'; x = rd(p)
old = 'puts("8192 existing and added opinion-source cases PASS");'; assert x.count(old) == 1
wr(p, x.replace(old, 'puts("8192 existing and added opinion-source cases\\n00700780_TEST PASS");'))
# allocatorunit63: owner comment; the stand-in static IsBlackArea becomes the PDB member IsNodeBlack (one header line, inside the existing opt-in)
A = H + '/allocatorunit63'; p = A + '/rebuild/src/compiled/00/a6/CMemoryAllocatorVariableSize_RemoveFromTree_00a64ef0.cpp'; s = rd(p)
old = s[s.index('// Option S proposal.'):s.index('enum { RB_RED')]
s = s.replace(old, '''// Option S owner (lib_memory_allocator_variable_size.obj): the six red-black tree methods in retail address order:
// 0x00A64680 RotateLeft, 0x00A646E0 RotateRight, 0x00A64740 InsertFixup, 0x00A64910 RemoveFromTreeFixup,
// 0x00A64E70 InsertIntoTree, 0x00A64EF0 RemoveFromTree. Both PDBs give all six as ordinary (non-inline) methods of this object.
// Retail inlines every rotation into its caller except one RotateRight call in RemoveFromTreeFixup (+0x106); RotateLeft has no retail caller.
''')
a = s.index('static inline bool IsBlackArea'); b = s.index('}\n', a) + 2
s = s[:a] + s[b:].lstrip('\n'); wr(p, s.replace('IsBlackArea(', 'IsNodeBlack('))
os.makedirs(A + '/include/engine', exist_ok=True); h = rd(INC + '/engine/CMemoryAllocatorVariableSize.h')
old = '    void RemoveFromTreeFixup(CMemoryArea* area, const CDeletedNodeChildInfo* info);\n'; assert h.count(old) == 1
wr(A + '/include/engine/CMemoryAllocatorVariableSize.h', h.replace(old, old + '    bool IsNodeBlack(const CMemoryArea* pnode) const { return pnode == 0 || pnode->Colour == 1; }   // FableWin.pdb ?IsNodeBlack@CMemoryAllocatorVariableSize@@IBE_NPBVCMemoryArea@1@@Z (inlined everywhere in release)\n'))
# eventunit63: Codex's private header overlay (AFTER_MERGE.json), each anchor required to be unique
E = H + '/eventunit63/include'; os.makedirs(E + '/libpk', exist_ok=True)
for r in json.load(open(X + '/owner-checks/eventunit63/AFTER_MERGE.json')):
    d = E + '/' + r['file']
    if not os.path.exists(d): shutil.copy(INC + '/' + r['file'], d)
    s = rd(d); assert s.count(r['old_text']) == 1, r['file']; wr(d, s.replace(r['old_text'], r['new_text']))
