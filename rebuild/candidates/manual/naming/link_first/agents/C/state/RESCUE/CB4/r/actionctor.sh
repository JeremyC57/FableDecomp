# header edits of C_ACTIONCTOR_1 from the reader's blocks, onto the present tree -> in/C_SIG_4/hdr and q/engine
S=/tmp/claude-0/s/912842151751/scratchpad; L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; I=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_SIG_4; cd $S/wt_cb4_t; rm -rf $I/hdr/*
for r in $(cat $L/r/pa.good); do for h in $(grep -o '#include "engine/CCreatureAction_[A-Za-z_]*.h"' $S/r2/R3/new/$r.cpp | cut -d'"' -f2 | sed 's/engine.//'); do p=$S/r2/R3/blocks/$h.patch; [ -e $p ] || continue
git show origin/FullDecomp-C:rebuild/include/engine/$h > $I/hdr/$h; (cd $I/hdr; patch -s --binary -p4 < $p || patch -s -p4 < $p) || echo "FAIL $h"; done; done
rm -f $I/hdr/*.orig $I/hdr/*.rej; mkdir -p $L/q/engine; python3 $L/r/sighdr.py; cp $L/q/engine/CC{ombat,reature}ActionBase.h $I/hdr/; cp $I/hdr/*.h $L/q/engine/
