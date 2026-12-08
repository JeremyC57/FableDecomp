# censcan.py <lvw root> <regex>...: for every row object under the root (<addr>/<addr>.obj), the relocation and defined symbols matching any regex.
import sys,re,glob,subprocess,os
root=sys.argv[1]; pats=[re.compile(p) for p in sys.argv[2:]]
for f in sorted(glob.glob(root+'/**/[0-9a-f]*[0-9a-f].obj',recursive=True)):
    a=os.path.basename(f)[:-4]
    if not re.fullmatch(r'[0-9a-f]{8}',a) or os.path.basename(os.path.dirname(f))!=a: continue
    r=subprocess.run(['objdump','-r',f],capture_output=True,text=True).stdout
    rel={x.split()[-1] for x in r.splitlines() if re.match(r'^[0-9a-f]{8} ',x) and ('DISP32' in x.upper() or 'DIR32' in x.upper())}
    t=subprocess.run(['objdump','-t',f],capture_output=True,text=True).stdout
    dfn={x.split()[-1] for x in t.splitlines() if '(sec ' in x and '(sec  0)' not in x and '(sec -' not in x and '(scl   2)' in x}
    for s in sorted(rel|dfn):
        if any(p.search(s) for p in pats): print(f'{a}\t{"def" if s in dfn else "ref"}\t{s}')
