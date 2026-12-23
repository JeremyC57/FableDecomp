"""hand20.py: 20 random closed lines of SLOTS.tsv for reading by hand, from the exe alone (own section reader, nothing of the other tools): the dword at table + offset, the
row file that carries that address with its Leaf line, and what the patched file now declares for it."""
import struct, os, random, csv, re, glob, pickle, sys
ME = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); T = ME + '/tree'; E = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', E, 0x3c)[0]; n = struct.unpack_from('<H', E, pe + 6)[0]; h = pe + 24 + struct.unpack_from('<H', E, pe + 20)[0]
SEC = [struct.unpack_from('<IIII', E, h + 40*i + 8) for i in range(n)]
def dw(va):
    for vs, v, rs, rp in SEC:
        if v <= va - 0x400000 < v + rs: return struct.unpack_from('<I', E, rp + va - 0x400000 - v)[0]
rows = list(csv.DictReader(open(ME + '/SLOTS.tsv'), delimiter='\t', quoting=3)); tb = {r['table']: r['retail_address'] for r in csv.DictReader(open(ME + '/TABLES.tsv'), delimiter='\t', quoting=3)}
use = set(pickle.load(open(ME + '/work/pack.pkl', 'rb'))[0]); tb.update({'??_7CScriptThing@@6B@': '01238c8c', '??_7CScriptGameResourceObjectScriptedThingBase@@6B@': '0127094c'})   # the list has no address; from the rows' sources and the shared headers
random.seed(int(sys.argv[1]) if len(sys.argv) > 1 else 2026); random.shuffle(rows); k = 0; seen = set()
for r in rows:
    if r['object'] not in use or r['object'] in seen: continue
    seen.add(r['object']); k += 1; ta = [x for x in tb[r['table']].split() if x]; a = dw(int(ta[0], 16) + int(r['offset'], 16)) if ta else None
    f = [x for x in glob.glob(f'{T}/rebuild/src/compiled/{a >> 24:02x}/{a >> 16 & 255:02x}/*_{a:08x}.cpp')] if a else []; leaf = next((l[8:].strip() for l in open(f[0], errors='replace') if l.startswith('// Leaf:')), '') if f else 'no row'
    p = glob.glob(f'{ME}/patches/*/{r["object"]}.diff')[0]; m = re.match(r'\?\??(?:_[A-Z])?(\w+?)@', r['name_of_the_retail_row']); add = [l[1:].strip() for l in open(p, errors='replace') if l.startswith('+') and m and re.search(r'\b%s\b' % m.group(1), l)]
    if not add and a: add = ['header: ' + l.strip() for g in glob.glob(ME + '/blocks/*Slots.h') for l in open(g) if '0x%08X' % a in l]
    if not add: add = [l[1:].strip() for l in open(p, errors='replace') if re.match(r'\+.*(FABLE_SLOT_(FIRST|LAST)|Slots.h)', l)][:3]
    print(f"{k}. {r['object']} {r['table'][4:70]} +{r['offset']}\n   exe: table {ta} -> {a and '%08x' % a}, list says {r['retail_address']}; row {os.path.basename(f[0]) if f else '-'}\n   Leaf {leaf[:110]}\n   list name {r['name_of_the_retail_row'][:110]}\n   was {r['name_used'][:80]}\n   patch {add[:3]}")
    if k == 20: break
