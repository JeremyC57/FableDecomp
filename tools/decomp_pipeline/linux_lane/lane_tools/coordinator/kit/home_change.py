#!/usr/bin/env python3
"""home_change.py --report <kit> <measure.tsv> : prints every row whose own COMDAT selection changes, stated or not (measure.tsv: all rows of the kit).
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
MAY = ('00c69870', '00c69880', '00c698d0', '00c6a280', '00c75530',   # EXTRA_RULES 2026-12-22, five reverb rows
       '00c1f540', '00c1fea0', '00c1fef0', '00c202f0',   # EXTRA_RULES 2026-12-23, four libpk item destructors
       '00c1ff20', '00c1ff90', '00c20000', '00c1f550', '00c1f5a0', '00c1f5f0', '00c200d0', '00c20150', '00c201d0',   # EXTRA_RULES 2026-12-23, nine more of them
       '00c09b70',   # ~CItemList, inline-dtor header opt-in with a harness home (kit GEN_CTR_1)
       '00c09f30', '00c0a610', '00c0a5c0',   # the destructor and the two constructors of the two item lists, the same rule (kit NE3_ITEM_LISTS_1): retail has them inline in 0x00C0A6D0, 0x00C10400, 0x00C104F0
       # account B, 2026-12-23: inline functions of shared headers; the code at the named places in Fable.exe was read (inline_places.py)
       '006689e0', '006b62b0', '004a8f50',   # kit B_UIQUEST_1
       '004afd80', '00a0bd00', '009ea2b0', '009ea2e0',   # kits B_EVENTVEC_QUEST_1, B_SOUNDBANK_1, B_CONSTRUCT_2
       '007f9f00',   # kit B_TARGETSORT_1
       '00aa7590', '00aa75c0', '00aa76d0', '00abc890', '00abc7b0',   # kit B_CHUNKEDFILE_1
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
       '006af2b0', '00401400',   # ... CMessageEventFilter_IsOriginatedByThing's constructor, inline at 0x009415B0; ??_I, the compiler's own vector destructor iterator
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
    """every selection change of the kit's rows, stated or not; it only reports, a wrong HOME_CHANGE.tsv is stopped by main()"""
    lines, _ = read(kit); n = same = 0; out = []
    for l in open(measure, encoding='utf-8').read().splitlines():
        q = l.split('\t')
        if len(q) != 5: out.append('SELECTION_CHANGE unreadable line: %s' % l[:120]); continue
        try: a, b = (selection(p, x) if os.path.exists(p) else None for p, x in ((q[1], q[3]), (q[2], q[4])))
        except Exception as e: out.append('SELECTION_CHANGE %s not measured: %s: %s' % (q[0], type(e).__name__, str(e)[:120])); continue      # a report never stops a landing
        if a is None or b is None: out.append('SELECTION_CHANGE %s not measured: its function is not found in the %s object' % (q[0], 'HEAD' if a is None else 'new')); continue
        n += 1
        if a == b: same += 1; continue
        k = kind(q[4])
        out.append('SELECTION_CHANGE %s %s -> %s %s %s' % (q[0], name(a), name(b), 'stated in ' + FILE if q[0] in lines else 'NOT STATED (%s)' % (k or 'no template and no deleting destructor'), q[4]))
    for x in out: print(x)
    print('SELECTION_CHANGE summary: %d rows measured, %d unchanged, %d changed, %d not measured' % (n, same, n - same, len(out) - (n - same)))
    return 0
if __name__ == '__main__':
    if len(sys.argv) == 4 and sys.argv[1] == '--report': sys.exit(report(*sys.argv[2:4]))
    if len(sys.argv) != 4: sys.exit(__doc__)
    sys.exit(main(*sys.argv[1:4]))
