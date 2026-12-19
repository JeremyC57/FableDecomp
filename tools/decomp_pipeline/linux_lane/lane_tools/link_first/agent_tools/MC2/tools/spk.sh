#!/bin/bash
# print SPEAK GetScriptThing temp slots + metric for built variants
cd /tmp/claude-0/s/998039617953/scratchpad/p8_mc2
for f in "$@"; do q=${f%.cpp}.q; python3 tools/met.py $q | tr '\n' ' '; python3 tools/side.py $q 0 1700 | grep -A2 "lea e[a-d]x, \[esp + 0x1[3-7][0-9a-f]\]" | grep -B2 "lea ecx, \[esp + 0x18\]" | grep "0x1[3-7]" | awk '{print $NF}' | tr '\n' ' '; echo; done
