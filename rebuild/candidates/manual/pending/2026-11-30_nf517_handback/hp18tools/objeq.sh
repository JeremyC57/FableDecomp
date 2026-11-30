#!/usr/bin/env bash
# objeq.sh <head.obj> <new.obj>: whole-object HEAD v new: symbol table (name, section, class) and every section's bytes + relocations,
# compared in scratch (work/objeq/); prints SYMS_EQUAL|SYMS_DIFF n and SECTIONS_EQUAL|SECTIONS_DIFF n. No bytes printed.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF517/work/objeq; mkdir -p $W
objdump -t "$1" | grep -E '^\[' | sed -E 's/^\[ *[0-9]+\]//; s/\(fl 0x[0-9a-f]+\)//' | grep -v '\.file' | grep -v 'value 0x' > $W/h.sym 2>/dev/null
objdump -t "$1" | grep -E '^\[' | awk '{print $NF}' | grep -v -i '\.cpp$' | sort > $W/h.names; objdump -t "$2" | grep -E '^\[' | awk '{print $NF}' | grep -v -i '\.cpp$' | sort > $W/n.names
secs() { objdump -h "$1" | awk '/^ *[0-9]+ /{print $2}' | grep -v -i 'debug' | sort -u; }
dump() { for s in $(secs "$1"); do objdump -s -r -j "$s" "$1" | tail -n +4; done; }
dump "$1" > $W/h.sec; dump "$2" > $W/n.sec
d1=$(diff $W/h.names $W/n.names | grep -c '^[<>]'); d2=$(diff $W/h.sec $W/n.sec | grep -c '^[<>]')
[ $d1 = 0 ] && echo SYMS_EQUAL || { echo "SYMS_DIFF $d1"; diff $W/h.names $W/n.names | grep '^[<>]' | head -20; }
[ $d2 = 0 ] && echo SECTIONS_EQUAL || echo "SECTIONS_DIFF $d2"
