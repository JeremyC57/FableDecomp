# gen_rtree.py PROBEDIR KITDIR SPEC.json : write commented R-B1-2 row sources from probe sources (t<addr>.cpp) and KIT/HAND/DESCRIPTIVE files
import sys, json, re, os, subprocess
pd, kd, spec = sys.argv[1], sys.argv[2], json.load(open(sys.argv[3]))
cs = {l.split('\t')[0]: l.rstrip('\n').split('\t')[2] for l in open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_lf15/census_self.tsv')}
kit = ['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n']; hand = []; desc = []
for p in spec:
    t, c, cal = p['tree'], p['cont'], p['callee']; T, C, CAL = t.upper(), c.upper(), cal.upper()
    ck = p['kind']   # map / set
    for a in (t, c):
        src = open(os.path.join(pd, 't%s.cpp' % a)).read(); leaf = re.search(r'^// Leaf: (\S+)', src, re.M).group(1); body = src.split('\n', 1)[1]
        if a == t:
            head = ['// std::_Rb_tree<...>::~_Rb_tree() of the %s tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x%s' % (p['type'], CAL),
                    '//   on the root, then the header\'s left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)',
                    '// Leaf: ' + leaf,
                    '// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, 66-byte shape, speed TU; %s' % (T, p.get('tree_ref', 'unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).')),
                    '// Identity (LF16, ruling R-B1-2): the tree type is the proven callee\'s: 0x%s is STLport _M_erase of %s (%s, Ego_r.pdb; see that row).' % (CAL, p['type'], p['member']),
                    '//   Retail holds two bodies over that callee that differ only in their rel32 call displacements (same targets), 0x%s and 0x%s: the tree\'s destructor' % (T, C),
                    '//   and the container\'s (which holds the tree as its member _M_t and inlines this whole body). Retail links without identical-COMDAT folding',
                    '//   (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.',
                    '// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name (none in any set); %s; (b) $MAP has no name at either address;' % p['pdbnote'],
                    *(p['tree_order'] if 'tree_order' in p else ['//   (c) retail neighbours decide: this body directly follows the tree constructor ??0?$_Rb_tree<..> 0x%s (agree_std) and 0x%s directly follows' % (p['treector'].upper(), C),
                    '//   %s::%s() 0x%s (agree_pdb): VC7.1 emitted each constructor and destructor together. Descriptive-by-library (descriptive_names.tsv line).' % (ck, ck, p['contctor'].upper())]),
                    '// Was the stand-in ??1CRetailTree_erase%s@@QAE@XZ %s, shared with 0x%s (group-1 collision).' % (cal, p.get('was', 'over a local node model'), C)]
        else:
            form = ('// Form: STLport\'s map has no user-declared destructor; the header\'s existing opt-in declares it and this row supplies the same empty body (the\n'
                    '//   member tree\'s destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.') if ck == 'map' else \
                   ('// Form: the existing opt-in FABLE_RETAIL_SPEECH_SET_DTOR26 gives std::set its empty out-of-line destructor (landed form, B_RTREEDTOR_9); the\n'
                    '//   explicit instantiation emits the copy retail keeps.')
            head = ['// std::%s::~%s() -- STLport 4.6 container destructor: the member tree\'s ~_Rb_tree inline (clear(): _M_erase 0x%s on the root when the' % (p['ctype'], ck, CAL),
                    '//   tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)',
                    '// Leaf: ' + leaf,
                    '// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, 66-byte shape, speed TU; %s' % (C, p.get('cont_ref', 'unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).')),
                    '// Identity (LF16, ruling R-B1-2): %s (%s, Ego_r.pdb), whose tree\'s _M_erase is the proven callee 0x%s; %s.' % (p['ctype'], p['member'], CAL, p['contname']),
                    '//   Twin of 0x%s (the tree destructor; same bytes but the rel32 displacements). Order: this body directly follows %s::%s() 0x%s (agree_pdb),' % (T, ck, ck, p['contctor'].upper()),
                    '//   the container\'s constructor (VC7.1 emits a container\'s constructor and destructor together); see 0x%s for the checks.' % T,
                    form,
                    '// Was the stand-in ??1CRetailTree_erase%s@@QAE@XZ %s, shared with 0x%s (group-1 collision).' % (cal, p.get('was', 'over a local node model'), T)]
        open(os.path.join(kd, 'src', a + '.cpp'), 'w').write('\n'.join(head) + '\n' + body)
        kit.append('%s\tLF16\trespell\tX_self\tself_other\t%s\t%s\t\n' % (a, leaf, a))
        if not p.get('nohand'): hand.append('%s\t?Erase@CRetailTree_erase%s@@QAEXPAUnode@1@@Z\t%s\t%s\n' % (a, cal, cs[cal], cal))
        if a == t and 'desc_basis' in p:
            desc.append('add\t%s\t%s\t%s\tR-B1-2 + EXTRA_RULES tree-member run (ead02e1e72), LF16\n' % (a, leaf, p['desc_basis']))
        elif a == t or not p['contpdb']:
            other = C if a == t else T
            desc.append('add\t%s\t%s\tbest-evidence:callee spelling 0x%s + retail neighbours (pair 0x%s / 0x%s: the tree dtor 0x%s directly follows the tree ctor 0x%s, the %s dtor 0x%s directly follows %s::%s 0x%s; PDB name sets hold no ~_Rb_tree%s, $MAP no name)\tR-B1-2, LF16\n'
                        % (a, leaf, CAL, T, C, T, p['treector'].upper(), ck, C, ck, ck, p['contctor'].upper(), '' if p['contpdb'] else (' and no ~' + ck + ' of this type')))
open(os.path.join(kd, 'KIT.tsv'), 'w').write(''.join(kit)); open(os.path.join(kd, 'HAND_ADD.tsv'), 'w').write(''.join(hand)); open(os.path.join(kd, 'DESCRIPTIVE.add'), 'w').write(''.join(desc))
print(len(kit) - 1, 'rows', len(desc), 'descriptive')
