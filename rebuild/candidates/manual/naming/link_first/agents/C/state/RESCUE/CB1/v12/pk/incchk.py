import re,sys,os,glob
roots=sys.argv[2].split(':'); seen=set()
def go(h,frm):
    if h in seen: return
    seen.add(h)
    for r in roots:
        p=r+'/'+h
        if os.path.isfile(p):
            for x in re.findall(r'^\s*#\s*include\s+"([^"]+)"',open(p,errors='replace').read(),re.M): go(x,h)
            return
    print('MISSING',h,'from',frm)
for f in open(sys.argv[1]).read().split():
    for x in re.findall(r'^\s*#\s*include\s+"([^"]+)"',open(f,errors='replace').read(),re.M):
        if 'compiled' not in x: go(x,f[-12:-4])
