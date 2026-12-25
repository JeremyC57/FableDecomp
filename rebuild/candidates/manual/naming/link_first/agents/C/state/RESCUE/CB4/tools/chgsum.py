# chgsum.py KIT: per row, what the draft changes beside names: headers added/removed, classes of its own removed/added, switches and pragmas added/removed
import sys,re,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'; K=sys.argv[1]; I=L+'in/'+K
f={p[-12:-4]:p for p in glob.glob(S+'wt_cb4_t/rebuild/src/compiled/*/*/*.cpp')}
st=lambda t:re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
g=lambda p,t:set(re.findall(p,t,re.M))
for r in open(I+'/rows.txt').read().split():
    a,b=st(open(f[r],errors='replace').read()),st(open(I+'/src/'+r+'.cpp',errors='replace').read()); o=[]
    for n,p in (('inc',r'^\s*#include\s+["<]([^">]+)'),('sw',r'^\s*#define\s+(\w+)'),('prag',r'^\s*#pragma\s+(.*?)\s*$'),('cls',r'^\s*(?:template\s*<[^>]*>\s*)?(?:struct|class)\s+(\w+)[^;{]*\{')):
        x,y=g(p,a),g(p,b)
        if y-x: o.append(f'+{n} '+','.join(sorted(y-x)))
        if x-y: o.append(f'-{n} '+','.join(sorted(x-y)))
    print(r,' | '.join(o) if o else '=')
