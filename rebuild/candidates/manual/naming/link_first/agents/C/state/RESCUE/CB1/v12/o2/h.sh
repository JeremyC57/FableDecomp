#!/bin/bash
# h.sh HEADER...: shared headers without comment lines and offset asserts
H=$(ls -d $L/v12/kt/head_*); for a in "$@"; do echo "=== $a"; grep -v "^ *//\|^$\|STATIC_ASSERT" $H/rebuild/include/$a | cut -c1-${CUT:-190}; done
