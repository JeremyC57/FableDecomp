# thinp.py KIT ROW : the row whose file ROW includes and nothing else (followed to the end inside the kit)
import sys,re,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/e/'%sys.argv[1]; a=sys.argv[2]; p=''
while os.path.exists(R+a+'.cpp'):
    c=[l for l in open(R+a+'.cpp',encoding='latin-1').read().splitlines() if l.strip() and not l.strip().startswith('//')]
    m=re.match(r'\s*#\s*include\s*"\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',c[0]) if len(c)==1 else None
    if not m: break
    a=p=m[1]
print(p)
