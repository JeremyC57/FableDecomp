"""fieldmap_groups.py <out.tsv> <verdicts.tsv>...: HP10 item 3. gen_port FIELD_NO_EXACT_MAP rows (HP10's reason carries the K field's
kind / size / type and the real members covering the offset) by K field kind and by the real-side sub-shape, plus whether Ego_r.pdb's
layout (ghidra_out/struct_layouts_egor.tsv) has a member at that offset. Later files override earlier ones per address. Repo root."""
import sys, re, collections
rows = {}
for f in sys.argv[2:]:
    for l in open(f).read().splitlines()[1:]:
        q = l.split('\t'); rows[q[0]] = (q[3], q[2], f.split('/')[-1])
L = collections.defaultdict(list); cur = None
for l in open('ghidra_out/struct_layouts_egor.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if q[0] == '@STRUCT': cur = q[1]; continue
    if cur and len(q) >= 5 and q[0] == cur:
        try: L[cur].append((int(q[2]), q[3], q[4]))
        except ValueError: pass
out = open(sys.argv[1], 'w'); out.write('address\tclass\tsource\tk_kind\tsubshape\tk_field\treal_cover\tpdb_member_at_offset\n')
ck = collections.Counter(); cs = collections.Counter()
for a, (cls, r, f) in sorted(rows.items()):
    m = re.search(r'\((\w+)@0x([0-9a-f]+)\) kind=(\w+) size=(\w+) type=(.*?) real=(.*)$', r)
    if not m: out.write(f'{a}\t{cls}\t{f}\t-\t{r}\t-\t-\t-\n'); ck[r] += 1; cs[r] += 1; continue
    fn, off, kind, sz, typ, real = m.groups(); off = int(off, 16); first = real.split('|')[0]
    pdb = [f'{n}:{t}' for o, t, n in L.get(cls, []) if o == off][:2]
    if real == 'NONE': sub = 'real_has_no_member_at_offset'
    elif ':bitfield' in first: sub = 'real_member_is_bitfield'
    elif re.search(r'(^|\|)(_pad\w*|Unmodeled\w*):', real): sub = 'real_bytes_are_padding'
    elif ':array' in first and '.' not in first.split(':')[0]: sub = 'real_member_opaque_array'
    else: sub = 'real_record_k_models_inner_piece'
    ck[kind] += 1; cs[sub] += 1
    out.write(f'{a}\t{cls}\t{f}\t{kind}\t{sub}\t{fn}@0x{off:x}:{sz}:{typ}\t{real}\t{";".join(pdb) or "-"}\n')
out.write('\n'); [out.write(f'# kind {k}\t{v}\n') for k, v in ck.most_common()]; [out.write(f'# subshape {k}\t{v}\n') for k, v in cs.most_common()]
print(len(rows), ck.most_common(), cs.most_common())
