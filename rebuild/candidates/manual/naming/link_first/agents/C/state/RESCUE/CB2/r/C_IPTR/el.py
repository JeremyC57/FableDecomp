# el.py [ROW..] : the source line of each compile error of report.tsv
import re,sys
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR/'
for l in open(R+'report.tsv'):
    c=l.rstrip('\n').split('\t')
    if c[1]!='COMPILE' or (sys.argv[1:] and c[0] not in sys.argv[1:]): continue
    m=re.search(r'([\w]+\.(?:cpp|h))\((\d+)\) : error (C\d+)(.*)',c[3])
    if not m: print(c[0],'?',c[3][-100:]); continue
    s=open(R+'e/%s.cpp'%c[0]).read().split('\n')[int(m[2])-1].strip()[:150] if m[1].startswith(c[0]) else m[1]
    print(c[0],m[3],m[4][:70],'|',s)
