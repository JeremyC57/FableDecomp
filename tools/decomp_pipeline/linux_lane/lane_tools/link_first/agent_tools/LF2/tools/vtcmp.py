# vtcmp.py OBJ SYM=RETAILVA ... : compare an emitted ??_7's relocations slot by slot with retail's vtable (names via self_symbols / reloc_bindings)
import sys, os, struct, subprocess, re, collections
EXE = os.environ['FABLE_EXE']; d = open(EXE, 'rb').read()
e = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, e + 6)[0]; so = e + 24 + struct.unpack_from('<H', d, e + 20)[0]
secs = [struct.unpack_from('<8sIIII', d, so + 40 * i) for i in range(n)]
def rd(va):
    for nm, vs, vaddr, rs, ro in secs:
        if 0x400000 + vaddr <= va < 0x400000 + vaddr + rs: return struct.unpack_from('<I', d, ro + va - 0x400000 - vaddr)[0]
W = os.environ.get('W', '/tmp/claude-0/s/998039617953/scratchpad/wt_mc1')
names = collections.defaultdict(set)
for l in open(W + '/rebuild/oracles/self_symbols.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1 and re.fullmatch('[0-9a-f]{8}', q[0]): names[int(q[0], 16)].add(q[1])
for l in open(W + '/rebuild/oracles/reloc_bindings.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1 and re.fullmatch('[0-9a-f]{8}', q[1]): names[int(q[1], 16)].add(q[0])
obj = sys.argv[1]
out = subprocess.run(['objdump', '-r', '-j', '.rdata', obj], capture_output=True, text=True).stdout
# objdump -r prints per-section relocs; we need per-symbol mapping: use objdump -t to find the vtable symbol section numbers
tab = subprocess.run(['objdump', '-t', obj], capture_output=True, text=True).stdout
full = subprocess.run(['objdump', '-r', obj], capture_output=True, text=True).stdout
# split relocation blocks in order of sections; map section index by order of headers
hdr = subprocess.run(['objdump', '-h', obj], capture_output=True, text=True).stdout
blocks = re.split(r'RELOCATION RECORDS FOR \[(.*?)\]:', full)[1:]
blocks = list(zip(blocks[0::2], blocks[1::2]))
symsec = {}
for l in tab.splitlines():
    m = re.match(r'\[\s*\d+\]\(sec\s+(\d+)\).*\(scl\s+(\d+)\).*0x([0-9a-f]+) (\S+)$', l)
    if m: symsec.setdefault(m.group(4), (int(m.group(1)), int(m.group(3), 16)))
rdata_blocks = [b for b in blocks if b[0].startswith('.rdata')]
# match by section number order of .rdata sections with relocs
secidx = [int(m.group(1)) + 1 for m in re.finditer(r'^\s*(\d+)\s+\.rdata', hdr, re.M)]
for arg in sys.argv[2:]:
    sym, va = arg.split('='); va = int(va, 16)
    sec, off = symsec[sym]
    # find the block for section 'sec': count .rdata sections with relocations
    k = None
    allsecs = [(int(m.group(1)) + 1, m.group(2)) for m in re.finditer(r'^\s*(\d+)\s+(\S+)', hdr, re.M)]
    relocsecs = [s for s in allsecs if s[1] != '.drectve']
    # pair blocks with sections that have relocs, in order
    ri = 0; pairs = {}
    withrel = [s for s in allsecs]
    bi = 0
    for s in allsecs:
        if bi < len(blocks) and blocks[bi][0] == s[1]:
            pairs[s[0]] = blocks[bi][1]; bi += 1
    rel = pairs[sec]
    ents = [(int(m.group(1), 16), m.group(2)) for m in re.finditer(r'^([0-9a-f]{8})\s+\S+\s+(\S+)', rel, re.M)]
    ents = sorted(e for e in ents if e[0] >= off)
    bad = 0
    for i, (o, s) in enumerate(ents):
        slot = (o - off) // 4; r = rd(va + 4 * slot); nm = names.get(r, set())
        ok = s in nm
        if not ok: bad += 1
        print(f'{sym[:40]} slot {slot:3d} {s}  retail {r:08x} {"OK" if ok else "?? " + ";".join(sorted(nm))[:150]}')
    print(f'{sym}: {len(ents)} slots, {bad} unmatched')
