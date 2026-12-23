#!/bin/bash
# scrub.sh KIT: scratch paths in the kit's text files become $S (tools read none of them)
grep -rlF "$S" $KITS/$1 | while read f; do sed -i "s#$S#\$S#g; s#Z:[^ ]*scratchpad#\$S#g" "$f"; echo "scrubbed ${f#$KITS/}"; done
grep -rIl "/tmp/claude" $KITS/$1 | head
