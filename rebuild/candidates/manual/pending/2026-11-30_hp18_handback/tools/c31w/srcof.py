# srcof.py <addr...>: landed Source / TestSource (repo-relative) per address, from build_candidates.ps1 (run from the repo root)
import sys; sys.path.insert(0, 'tools/decomp_pipeline'); a = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
ent = ns.landed_rows()
for x in a:
    x = x.lower().replace('0x', ''); e = ent.get(x)
    print(x, ('rebuild/src/compiled/' + e['Source']) if e else 'NOT_LANDED', ('rebuild/tests/' + e['TestSource']) if e and e.get('TestSource') else '-', e.get('CompilerFlags', '-') if e else '-')
