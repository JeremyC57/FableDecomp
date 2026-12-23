"""mk_b6.py: makes respell_batch_b6.py (untracked, wt2) from the stock builder"""
D='/opt/fable_lane/p9_b6/wt2/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/'
t=open(D+'respell_batch.py').read()
def r(a,b):
    global t; assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
s=open('/opt/fable_lane/p9_b6/k20/respell_batch_same.py').read().split('\n')
l1=[l for l in s if 'FABLE_RB_SAMENAME' in l]; assert len(l1)==2
st=t.split('\n')
# insert after the lines preceding them in the same-file copy
for l in l1:
    i=s.index(l); prev=s[i-1]; j=[k for k,x in enumerate(st) if x==prev]; assert len(j)==1,(prev,len(j)); st.insert(j[0]+1,l)
t='\n'.join(st)
r("""        for ln in lns:
            if ln['X'] in hs and ln['P'] in ns and""","""        NA_ = lambda s_: re.sub(r'\\?A0x[0-9a-f]{8}', '?A0x', s_)   # B6: an anonymous-namespace hash follows the build path; take the object's own
        for ln in lns:
            for k_, set_ in (('X', hs), ('P', ns)):
                if '?A0x' in ln[k_] and ln[k_] not in set_:
                    c_ = sorted({n_ for n_ in set_ if NA_(n_) == NA_(ln[k_])})
                    if len(c_) == 1: ln[k_] = c_[0]
            if ln['X'] in hs and ln['P'] in ns and""")
r("""            far = tgt_of.get(p, set()) - {ln['target']}
            if far""","""            far = tgt_of.get(p, set()) - {ln['target']}
            # B6 (as B_LISTSWAP_1): p leaves its other target in this same kit: it is not that home's self after the kit, and every census binder of the pair is respelt
            far = {f for f in far if not ((P_.get(f + '#self') != p or any(k['target'] == f and k['self'] == 'y' and k['X'] == p and k['P'] != p for k in L))
                                          and B.get((p, f), set()) <= {k['owner'] for k in L if k['target'] == f and k['X'] == p} | {f})}
            if far""")
r("""    dels = [c for c in tch if c[0] == 'delete']
    if not dels""","""    rehomed = {c[1] for c in tch if c[0] == 'add'}   # B_LISTSWAP_1: a deleted line whose symbol gets a new home in this kit leaves no orphan
    dels = [c for c in tch if c[0] == 'delete' and c[1] not in rehomed]
    if not dels""")
r("def cc(src, obj, kv):","""def headkv(o, kv):   # B6: HEAD's objects take HEAD's catalog flags when the kit edits them (CATEDITS.tsv)
    p = os.environ.get('FABLE_RB_CATEDITS', '')
    for l in (open(p).read().splitlines() if p and os.path.exists(p) else []):
        q = l.split('\\t')
        if q[0] == o and q[1] == 'CompilerFlags': return dict(kv, CompilerFlags='' if q[2] == '-' else q[2])
    return kv
def cc(src, obj, kv):""")
r("okh = cc(sp, ho, kv)","okh = cc(sp, ho, headkv(o, kv))")
r("try: okc = cc(sp_, ob, ent[row])","try: okc = cc(sp_, ob, headkv(row, ent[row]))")
r("hl = P_.get(o + '#self') or ''; nl = sm.get(hl, hl)\n        pk =",
  "hl = P_.get(o + '#self') or ''\n        if '?A0x' in hl and hl not in hs: hl = next(iter(c_ for c_ in [sorted(n_ for n_ in hs if NA_(n_) == NA_(hl))] if len(c_) == 1), [hl])[0]   # B6: the table's hash is another build path's; take the object's own, so that the rename map is found\n        nl = sm.get(hl, hl)\n        pk =")
r('    tch = definer_check(tch, ok, out)   # (N4_TOOLS1)',
  "    ah_, dk_ = set(), []   # B6 (B_SH_MORPHS): apply_table and the table's readers compare anonymous-namespace names without the ?A0x digits; the second add of one name at one home repeats the first\n    for c_ in tch:\n        k_ = (re.sub(r'\\?A0x[0-9a-f]{8}', '?A0x', c_[1]), c_[2])\n        if c_[0] == 'add' and '?A0x' in c_[1]:\n            if k_ in ah_: print('add left out, same name but for the ?A0x digits:', c_[1][:70], c_[2], c_[3]); continue\n            ah_.add(k_)\n        dk_.append(c_)\n    tch = dk_\n    tch = definer_check(tch, ok, out)   # (N4_TOOLS1)")
open(D+'respell_batch_b6.py','w').write(t)
open('/opt/fable_lane/p9_b6/tools/respell_batch_b6.saved.py','w').write(t)
