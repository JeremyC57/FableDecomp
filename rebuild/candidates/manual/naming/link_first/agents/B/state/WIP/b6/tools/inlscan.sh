#!/bin/bash
# inlscan.sh ADDR SRC : SRC without its inline_depth pragmas and with an inline ~CScriptThing, plain and under a row of /d2inlT and /d2inlS values
cd /opt/fable_lane/p9_b6; a=$1; o=try/d8/$a.np.cpp
python3 - $2 $o <<'P'
import sys
t=open(sys.argv[1]).read(); t='\n'.join(l for l in t.split('\n') if not l.startswith('#pragma inline_depth') and not l.startswith('// Flags:'))
c='inline CScriptThing::CScriptThing(const CScriptThing& other)'; assert t.count(c)==1
if 'inline CScriptThing::~CScriptThing()' not in t: t=t.replace(c,'inline CScriptThing::~CScriptThing() { }\n'+c)
open(sys.argv[2],'w').write(t)
P
for f in "" /d2inlT20 /d2inlT40 /d2inlT60 /d2inlT80 /d2inlT100 /d2inlT145 /d2inlS5 /d2inlS10 /d2inlS15 /d2inlS25; do { echo "// Flags: $f"; cat $o; } > try/d8/$a.f.cpp; [ -z "$f" ] && cp $o try/d8/$a.f.cpp; echo "$f | $(bash tools/tryw.sh try/d8/$a.f.cpp $a)"; done
