# test_g2g6.sh: sourced by test_tools02.sh (WT, R, N, T, NEW, ADV, CO, pass, fail, at, reset_wt are set there). Parts g2, g6, ns.
NB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch
# ------------------------------------------------------------------ G2 respell_batch.py
if [[ " $PARTS " == *" g2 "* ]]; then
  # positive: n06's access targets (all 52 TARGETS.tsv lines, the 30 it respelt and the 22 it left) as a kit file, at n06's landing parent.
  # respell_batch must make the letters-only edits itself and prove exactly n06's 36 owner rows, with n06's table deletes and moves.
  at a8d908992b^; K2=$S/names3/t02_g2_n06; rm -rf $K2; mkdir -p $K2
  python3 - $R/$ADV/n06/TARGETS.tsv > $T/g2_n06_kit.tsv <<'PY'
import sys, csv
print('# n06 replay: every TARGETS.tsv line'); print('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags')
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t'):
    print('\t'.join([r['target'], 'B1_fixable_access', 'access', 'P_self', 'respell_existing_model', r['pdb_spelling'], ','.join(b.split(':')[0] for b in r['binders'].split(',') if b), '']))
PY
  ( cd $WT && python3 $NB/respell_batch.py prep $T/g2_n06_kit.tsv $K2 --auto && python3 $NB/respell_batch.py build $T/g2_n06_kit.tsv $K2 --kit-id n06r ) > $T/g2_n06.log 2>&1 || { tail -5 $T/g2_n06.log; fail "G2 n06 replay ran"; }
  d1=$(diff <(awk -F'\t' 'NR>1{print $1}' $R/$ADV/n06/OWNERS.tsv | sort) <(awk -F'\t' 'NR>1{print $1}' $K2/OWNERS.tsv | sort) | grep -c '^[<>]')
  d2=$(diff <(awk -F'\t' 'NR>1 && $1=="delete"{print $2"\t"$3}' $R/$ADV/n06/TABLE_CHANGES.tsv | sort) <(awk -F'\t' 'NR>1 && $1=="delete"{print $2"\t"$3}' $K2/TABLE_CHANGES.tsv | sort) | grep -c '^[<>]')
  d3=$(diff <(tail -n +2 $R/$ADV/n06/EXPECTED_MOVES.tsv | sort) <(tail -n +2 $K2/EXPECTED_MOVES.tsv | sort) | grep -c '^[<>]')
  if [ "$d1$d2$d3" = 000 ] && grep -q 'tracker check: matches' $T/g2_n06.log; then pass "G2 n06 replay: $(grep -c . $K2/OWNERS.tsv | awk '{print $1-1}') owners, table deletes and EXPECTED_MOVES equal n06's; $(tail -1 $T/g2_n06.log | cut -c1-150)"
  else tail -3 $T/g2_n06.log; fail "G2 n06 replay differs: owners $d1, deletes $d2, moves $d3"; fi
  # the kit it wrote passes the shared gate (the kit-local land_check route is the same script)
  cp -r $K2 $WT/$ADV/n06r; rm -rf $WT/$ADV/n06r/_work; ( cd $WT && git checkout -q -- rebuild && bash $ADV/n06r/land_check.sh $S/names3/run_t02_n06r ) > $T/g2_n06r_gate.log 2>&1
  grep -q '^KIT_N06R_GATES_PASS$' $T/g2_n06r_gate.log && pass "G2 kit n06r passes kit/land_check.sh ($(grep -c '^rename equality' $T/g2_n06r_gate.log) rename equalities, $(grep '^moves' $T/g2_n06r_gate.log))" || { tail -4 $T/g2_n06r_gate.log; fail "G2 kit n06r gate"; }
  find $S/names3/run_t02_n06r -name '*.obj' -delete 2>/dev/null; rm -rf $S/names3/run_t02_n06r/lv
  # negatives: a planted byte change and a planted local model of a headered class in two rows, after prep (hand edits)
  at a8d908992b^; K3=$S/names3/t02_g2_neg; rm -rf $K3; mkdir -p $K3
  ( cd $WT && python3 $NB/respell_batch.py prep $T/g2_n06_kit.tsv $K3 --auto ) > $T/g2_neg_prep.log 2>&1
  p1=$(cd $WT && git ls-files 'rebuild/src/compiled/*_0069b610.cpp'); p2=$(cd $WT && git ls-files 'rebuild/src/compiled/*_0090f9c0.cpp')
  echo 'int tools02_planted_function() { return 7; }' >> $WT/$p1
  printf 'class CThing { public: int tools02_planted; };\nint tools02_use(CThing* p) { return p->tools02_planted; }\n' >> $WT/$p2
  ( cd $WT && python3 $NB/respell_batch.py build $T/g2_n06_kit.tsv $K3 --kit-id neg ) > $T/g2_neg.log 2>&1
  grep -qP '^0069b610\t.*\tobjeq_rename fails' $K3/LEFT.tsv && pass "G2 negative: a planted function reverts 0x0069B610 (objeq_rename fails)" || fail "G2 negative byte change: $(grep -P '^0069b610' $K3/LEFT.tsv | head -1)"
  grep -qP '^0090f9c0\t.*\theader policy: gains SHARED_HEADER_AVAILABLE CThing' $K3/LEFT.tsv && pass "G2 negative: a planted local CThing model reverts 0x0090F9C0 (header policy)" || fail "G2 negative header: $(grep -P '^0090f9c0' $K3/LEFT.tsv | head -1)"
  [ -z "$(cd $WT && git status --porcelain -- $p1 $p2)" ] && pass "G2 negative: both rows restored to HEAD" || fail "G2 negative rows not restored"
  ! grep -qP '^(0069b610|0090f9c0)\t' $K3/OWNERS.tsv && pass "G2 negative: neither row is in the kit" || fail "G2 negative rows in OWNERS"
fi
# ------------------------------------------------------------------ G6 identity_screen.py
if [[ " $PARTS " == *" g6 "* ]]; then
  # settled case 1: t04's mouse-button swap at its landing parent (0x00A66C20 spelt Middle at 0x00A03E70 and Right at 0x00A03DC0)
  at 91007ac81a^; printf 'binder\tsymbol\ttarget\n00a66c20\t?SetAsMiddleMouseButtonHeld@CInputEvent@@QAEXABVC2DVector@@ABVC3DVector@@NN@Z\t00a03e70\n00a66c20\t?SetAsRightMouseButtonHeld@CInputEvent@@QAEXABVC2DVector@@ABVC3DVector@@NN@Z\t00a03dc0\n00a66c20\t?SetAsNothing@CInputEvent@@QAEXXZ\t00a03e70\n' > $T/g6_t04_in.tsv
  ( cd $WT && python3 $NB/identity_screen.py $T/g6_t04_in.tsv $T/g6_t04.tsv ) > $T/g6_t04.log 2>&1
  [ "$(awk -F'\t' 'NR>1{print $5}' $T/g6_t04.tsv | tr '\n' ' ')" = "respell_swap respell_swap unbound " ] && pass "G6 t04 swap: both lines respell_swap, PDB order $(awk -F'\t' 'NR==2{print $13}' $T/g6_t04.tsv); the planted pair reads unbound" || { cat $T/g6_t04.tsv; fail "G6 t04"; }
  # settled case 2: n10's duplicate self (0x006D7550 and 0x006D7490 both defined AddSuccessfulBlockParry; 0x00839940 called 0x006D7550)
  at 19842bb386^; printf 'binder\tsymbol\ttarget\n00839940\t?AddSuccessfulBlockParry@CTCHeroExperience@@QAEXXZ\t006d7550\n' > $T/g6_n10_in.tsv
  ( cd $WT && python3 $NB/identity_screen.py $T/g6_n10_in.tsv $T/g6_n10.tsv ) > $T/g6_n10.log 2>&1
  awk -F'\t' 'NR==2' $T/g6_n10.tsv | grep -qP '\tidentity_ruling\t006d7490\t.*duplicate self' && pass "G6 n10: identity_ruling, X is also the self of 0x006D7490 (duplicate self)" || { cat $T/g6_n10.tsv; fail "G6 n10"; }
  # the PLAN3 I-list (289 flagged lines) on the current tree: a verdict for every expanded line
  at origin/FullDecomp; ( cd $WT && python3 $NB/identity_screen.py $R/rebuild/candidates/manual/naming/plan3/kits/I_identity_screen.tsv $T/g6_I.tsv ) > $T/g6_I.log 2>&1 \
    && pass "G6 PLAN3 I-list at origin/FullDecomp: $(cat $T/g6_I.log)" || { tail -3 $T/g6_I.log; fail "G6 I-list"; }
  cp $T/g6_I.tsv $N/logs/IDENTITY_SCREEN_I.tsv 2>/dev/null
fi
# ------------------------------------------------------------------ naming_status: ??_7 classed by class (owner decision 4)
if [[ " $PARTS " == *" ns "* ]]; then
  at origin/FullDecomp
  # tools02b: after the coordinator applied tools02, origin already carries patch 02; reverse it for the baseline so the shift is still measured
  if (cd $WT && git apply -p1 --reverse --check $N/patches/02_naming_status_vftable_class.patch 2>/dev/null); then
    echo "note: patch 02 is already applied at origin/FullDecomp; the baseline is taken with it reversed"; (cd $WT && git apply -p1 --reverse $N/patches/02_naming_status_vftable_class.patch); fi
  ( cd $WT && python3 tools/decomp_pipeline/naming_status.py --out $T/ns0 --dump-rec $T/ns0.json ) > /dev/null 2>&1
  (cd $WT && git apply -p1 $N/patches/02_naming_status_vftable_class.patch) || fail "patch 02 does not apply"
  ( cd $WT && python3 tools/decomp_pipeline/naming_status.py --out $T/ns1 --dump-rec $T/ns1.json ) > /dev/null 2>&1 || fail "patched naming_status runs"
  python3 - $T/ns0.json $T/ns1.json $N/logs/VFT_SHIFT.tsv <<'PY' > $T/ns.txt; rc=$?
import json, sys, collections
b, a = json.load(open(sys.argv[1])), json.load(open(sys.argv[2])); C = collections.Counter; st = lambda r: (r or {}).get('status', '-')
cb, ca = C(st(r) for r in b.values()), C(st(r) for r in a.values())
mv = C((st(b.get(x)), st(a.get(x))) for x in set(a) | set(b) if st(b.get(x)) != st(a.get(x)))
vft = [x for x in a if any(n.startswith('??_7') for n in (a[x].get('names') or []))]
nonvft = [x for x in set(a) | set(b) if st(b.get(x)) != st(a.get(x)) and x not in vft]
with open(sys.argv[3], 'w') as f:
    f.write('# status counts before / after the tools02 naming_status change (??_7 classed by class), at origin/FullDecomp\nstatus\tbefore\tafter\tdelta\n')
    for s in sorted(set(cb) | set(ca)): f.write('%s\t%d\t%d\t%+d\n' % (s, cb[s], ca[s], ca[s] - cb[s]))
    f.write('#\nfrom\tto\taddresses\n')
    for (x, y), n in sorted(mv.items(), key=lambda kv: -kv[1]): f.write('%s\t%s\t%d\n' % (x, y, n))
    f.write('#\naddress\tfrom\tto\tvft_basis\tspellings\n')
    for x in sorted(x for x in vft if st(b.get(x)) != st(a.get(x))): f.write('%s\t%s\t%s\t%s\t%s\n' % (x, st(b.get(x)), st(a.get(x)), a[x].get('vft_basis', ''), ' || '.join(a[x].get('names') or [])[:300]))
basis = C(a[x].get('vft_basis', '') for x in vft if a[x].get('n_spellings') == 1)
print('moves %d (all on addresses with a ??_7 spelling: %s); agree_std %d -> %d; single-spelling vftable bases %s' % (sum(mv.values()), 'yes' if not nonvft else 'NO %d' % len(nonvft), cb['agree_std'], ca['agree_std'], dict(basis)))
e = a.get('012b4e08', {}); print('0x012B4E08: %s -> %s (%s)' % (st(b.get('012b4e08')), st(e), e.get('vft_basis')))
std_ok = all(st(a.get(x)) == 'agree_std' for x in vft if a[x].get('n_spellings') == 1 and all('@std@@' in n for n in a[x]['names']))
print('std-class vftables stay agree_std:', std_ok)
sys.exit(0 if not nonvft and std_ok and st(e) != 'agree_std' else 1)
PY
  [ $rc = 0 ] && pass "naming_status ??_7 by class: $(head -1 $T/ns.txt); $(sed -n 2p $T/ns.txt)" || { cat $T/ns.txt; fail "naming_status ??_7 change"; }
  # unit cases of vft_basis on the patched module
  ( cd $WT && python3 - <<'PY' ) > $T/ns_unit.txt 2>&1 && pass "vft_basis unit cases: $(tail -1 $T/ns_unit.txt)" || { cat $T/ns_unit.txt; fail "vft_basis unit cases"; }
import sys; sys.path.insert(0, 'tools/decomp_pipeline'); import naming_status as NS
rt = {v: k for k, v in NS.vft_context()[1].items()}
a_lbp = rt['CLandscapeBackgroundPatch']
cases = [('??_7CLandscapeBackgroundPatch@@6B@', a_lbp, 'rtti'), ('??_7CMemoryStream@@6B@', a_lbp, 'rtti_other'), ('??_7T@@6B@', '00400000', 'standin'),
         ('??_7?$basic_ios@DU?$char_traits@D@std@@@std@@6B@', '00400000', 'std'), ('??_7CThing@@6B@', '00400000', 'pdb_class'),
         ('??_7CNoSuchClassAnywhere@@6B@', '00400000', 'unverified'), ('?Foo@CThing@@QAEXXZ', '00400000', None),
         ('??_7CYesNo@NUISystem@@6BCComponentBase3_Retail@1@@', '0122f854', 'standin'),
         ('??_7CAEnvironmentInteraction@@6B@', '0122ed10', 'rtti_other'), ('??_7CAEnvironmentInteraction@NParticleEngine@@6B@', '0122ed10', 'rtti')]
cases.append(('??_7?$CPersistContext_TransferableVector@UCUIRegionInfo@@@@6B@', '01257178', NS.vft_basis('??_7?$CPersistContext_TransferableVector@UCUIRegionInfo@@@@6B@', '01257178')))
assert cases[-1][2] != 'rtti_other', 'a template instance must not read rtti_other against an argument-less RTTI name'
bad = [(s, t, NS.vft_basis(s, t), w) for s, t, w in cases if NS.vft_basis(s, t) != w]
print(*bad, sep='\n'); print('%d of %d' % (len(cases) - len(bad), len(cases))); sys.exit(1 if bad else 0)
PY
  reset_wt
fi
