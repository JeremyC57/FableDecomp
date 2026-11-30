"""clangfail_groups.py <out.tsv> <verdicts.tsv>...: HP10 item 3. Group gen_port ROW_CLANG_FAIL rows by error text (identifiers and
types replaced by placeholders) and write one line per row plus a count per group. Repo root."""
import sys, re, collections
rows = []
for p in sys.argv[2:]:
    for l in open(p).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 2 and q[2].startswith('ROW_CLANG_FAIL'): rows.append((q[0], q[2].split(':', 1)[1] if ':' in q[2] else '', p.split('/')[-1]))
def group(e):
    if e.startswith('no member named'): return 'no_member_named'
    if e.startswith('cannot initialize'): return 'cannot_initialize (stand-in / void* type in body)'
    if e.startswith('unknown type name'): return 'unknown_type (missing prerequisite include: ' + re.sub(r".*'(\w+)'.*", r'\1', e) + ')'
    if e.startswith('redefinition of'): return 'redefinition (row redefines a header entity)'
    if 'private member' in e or 'protected member' in e: return 'access (private / protected member)'
    if 'could not bind' in e: return 'reference_bind (stand-in type passed by reference)'
    if 'incomplete type' in e: return 'incomplete_type'
    if 'undeclared identifier' in e: return 'undeclared_identifier'
    if 'no matching function' in e: return 'no_matching_function'
    return 'other'
o = open(sys.argv[1], 'w'); o.write('address\tpopulation\tgroup\terror\n'); c = collections.Counter()
for a, e, p in rows:
    g = group(e); c[re.sub(r' \(missing.*', '', g)] += 1; o.write(f'{a}\t{p}\t{g}\t{e}\n')
o.write('\n# counts\n'); [o.write(f'# {k}\t{v}\n') for k, v in c.most_common()]
print(len(rows), c.most_common())
