import sys,re
n=int(sys.argv[1])
for a in sys.argv[2:]:
    t=[l for l in open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_AISTATE_6/b/%s.cpp'%a).read().split('\n') if l.strip() and not l.startswith('//')]
    i=[k for k,l in enumerate(t) if re.match(r'[\w:&*<> ]*\bCAIStateGroup_\w+::\w+\(',l)]
    s=max(0,(i[0] if i else 0)-n)
    print('=== '+a+(' SIZE' if any('optimize("s"' in l for l in t) else '')); print('\n'.join(x[:165] for x in t[s:]))
