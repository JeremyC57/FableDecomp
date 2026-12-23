#!/usr/bin/env python3
"""rowdata.py KIT_DIR OBJ_DIR --exe Fable.exe        land_check.sh step 4d

What the code of each kit row points at (texts, constants, exception records, jump tables, read-only data), compared with Fable.exe by link_first/gen/row_data.py.
The regrade masks these fields, so a wrong text or a wrong exception type passes it (link_first/ROW_FAULTS.tsv: 18 landed rows, found in the first linked exe).
OBJ_DIR: the gate's working folder (lv/<xx>/<xx>/<addr>/<addr>.obj) or a folder with <addr>.obj.
DIFFERS = exit 1. A row whose object is there but holds no function with retail's bytes = exit 1. A row without an object = exit 1,
except a toolchain-library row (its source has the `// Toolchain-library:` line), which is counted.
An empty rows.txt = exit 1, except for a header-only kit (found by account C, 2026-12-23).
"""
import argparse,glob,os,sys
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','link_first','gen'))
import lkcommon as L
import row_data as R
def header_only(kit):
    """a kit that changes shared headers only (EXTRA_RULES "Header-only kits"): it stages a header, and no row source, no ROWS.txt line and no OWNERS.tsv line"""
    def lines(f): p=os.path.join(kit,f); return [l for l in open(p,errors='replace') if l.strip()] if os.path.isfile(p) else []
    st=[os.path.relpath(os.path.join(d,f),os.path.join(kit,'stage')).replace(os.sep,'/') for d,_,fs in os.walk(os.path.join(kit,'stage')) for f in fs]
    return any(f.startswith('rebuild/include/') for f in st) and not any(f.startswith('rebuild/src/') for f in st) and not lines('ROWS.txt') and len(lines('OWNERS.tsv'))<2
def main():
    ap=argparse.ArgumentParser(); ap.add_argument('kit'); ap.add_argument('objs'); ap.add_argument('--src',default='rebuild/src/compiled'); ap.add_argument('--exe',default=os.environ.get('FABLE_EXE'))
    a=ap.parse_args(); od=a.objs.rstrip('/'); R.PE=L.PE(a.exe); n=bad=unread=none=lib=things=0; rows=sorted({l.strip().lower() for l in open(os.path.join(a.kit,'rows.txt')) if l.strip()})
    if not rows and header_only(a.kit): print(f'ROWDATA {os.path.basename(a.kit.rstrip("/"))}: header-only kit, no row to read'); return 0
    for x in rows:
        ps=[p for p in (f'{od}/{x}.obj',f'{od}/lv/{x[:2]}/{x[2:4]}/{x}/{x}.obj') if os.path.isfile(p)] or sorted(glob.glob(f'{od}/lv/*/*/{x}/{x}.obj'))
        if not ps:
            src=glob.glob(f'{a.src}/{x[:2]}/{x[2:4]}/*{x}.cpp')
            if src and all('Toolchain-library:' in open(s,errors='replace').read() for s in src): lib+=1
            else: none+=1; print('NO OBJECT',x)
            continue
        got=R.one((ps[0],[x]))[0][1]
        if got is None: unread+=1; print('NOT READ',x,'no function of the object has retail\'s bytes there'); continue
        n+=1; things+=sum(got[1].values())
        if got[0]: bad+=1; print('\n'.join('DIFFERS '+l.replace('\t','  ') for l in R.lines(x,got[0])))
    print(f'ROWDATA {os.path.basename(a.kit.rstrip("/"))}: {n} rows read, {things} things compared, {bad} rows differ, {unread} not read, {none} without an object, {lib} library rows left out')
    return 1 if bad or unread or none or not n+lib else 0
if __name__=='__main__': sys.exit(main())
