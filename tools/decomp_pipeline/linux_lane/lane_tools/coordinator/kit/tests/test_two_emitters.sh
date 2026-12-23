#!/bin/bash
# test_two_emitters.sh: land_check.sh's nohome_emitter with a list of emitters, on real objects (needs the lane's cl: source wine/env.sh first; run from the repo root).
# The functions are cut out of land_check.sh itself. Three small texts define ??1CB@@UAE@XZ as a pick-any copy: A stores the class table, B is empty, C does something else.
set -u
LT=$PWD/tools/decomp_pipeline/linux_lane/lane_tools; KT=$PWD/tools; [ -f $KT/comdat_cmp.py ] || KT=$LT/coordinator/kit
SRC=${1:-$LT/coordinator/kit/land_check.sh}; W=$(mktemp -d ${S:-/tmp}/te.XXXXXX); L=$W; mkdir -p $L/nohome
eval "$(sed -n '/^nohome_emitter() {/,/^neq=0/p' $SRC | sed '$d')"
mk() { printf '%s\n' "$2" > $W/$1.cpp; timeout 60 python3 -I $LT/c32x/fx/cc.py $W/$1.cpp $L/nohome/$1.obj > $W/$1.log 2>&1 || { echo "TEST ERROR: $1 does not compile"; cat $W/$1.log | head -5; exit 2; }; }
USE='struct D : CB { virtual ~D(); }; D::~D() { } void f(CB* p) { delete p; }'
mk 0000000a "extern int g; struct CB { virtual ~CB() { } }; $USE"
mk 0000000b "extern int g; struct __declspec(novtable) CB { virtual ~CB() { } }; $USE"
mk 0000000c "extern int g; struct CB { virtual ~CB() { g = 1; } }; $USE"
ok=1; t() { local want=$1 what=$2; shift 2; nohome_emitter "$@"; local rc=$?; [ $((rc != 0)) = $want ] && echo "PASS $what" || { echo "FAIL $what (rc $rc)"; ok=0; }; }
SY='??1CB@@UAE@XZ'; o() { echo $L/nohome/$1.obj; }
t 0 "one emitter, identical" 0000000a "$SY" $(o 0000000a)
t 1 "one emitter, other shape is refused" 0000000a "$SY" $(o 0000000b)
t 0 "two emitters, copy has the first shape" 0000000a,0000000b "$SY" $(o 0000000a)
t 0 "two emitters, copy has the second shape" 0000000a,0000000b "$SY" $(o 0000000b)
t 1 "two emitters, a third shape is refused" 0000000a,0000000b "$SY" $(o 0000000c)
t 1 "two emitters, name not in the object is refused" 0000000a,0000000b '??1CZ@@UAE@XZ' $(o 0000000a)
rm -r -- "$W"; [ $ok = 1 ] && echo "ALL PASS"; [ $ok = 1 ]
