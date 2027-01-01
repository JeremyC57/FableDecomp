#!/bin/bash
# run.sh REPO FABLE_EXE PYEMU [OUT] : the proof for the copy in 0x0053E4E0 again. REPO = a tree (its own text of 0x0053E4E0 is compiled), PYEMU = the folder with unicorn and capstone,
# OUT = a folder for the object and the output (default: a new one under TMPDIR). Ends with "SAME OUTPUT" when the result is emu.txt, line for line, and nothing refers to the copy.
set -e; H=$(cd "$(dirname "$0")" && pwd); R=$(cd "$1" && pwd); X=$2; export PYTHONPATH=$3; O=${4:-$(mktemp -d)}; mkdir -p "$O"; cd "$R"
G='??_G?$list@JV?$allocator@J@std@@@std@@QAEPAXI@Z'; D='??1?$list@JV?$allocator@J@std@@@std@@QAE@XZ'; P=$(ls rebuild/src/compiled/00/53/*_0053e4e0.cpp)
FABLE_ROOT=$R FABLE_REPO=$R C32X_TOOLSET= python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py "$R/$P" "$O/0053e4e0.obj" > "$O/cc.log"
run() { python3 "$H/emu_listflag.py" --exe "$X" --repo "$R" "$O/0053e4e0.obj" "$@"; }
(run 0053e880 --name "$G" --len 30 --mem listflag:4 --mut; run 0042ab73 --name "$D" --mem list:4 --mut) > "$O/emu.txt" 2>&1
python3 - "$O/0053e4e0.obj" "$G" <<'PY'
import struct, sys
b = open(sys.argv[1], 'rb').read(); _, ns, _, ps, nn, oh, _ = struct.unpack_from('<HHIIIHH', b, 0); st = ps + 18 * nn; names = {}; i = 0
while i < nn:
    o = ps + 18 * i; x = b[o:o + 8]; names[i] = (x.rstrip(b'\0') if x[:4] != b'\0' * 4 else b[st + struct.unpack_from('<I', x, 4)[0]:].split(b'\0', 1)[0]).decode('latin1'); i += 1 + b[o + 17]
n = f = 0
for k in range(ns):
    q = 20 + oh + 40 * k; r = struct.unpack_from('<I', b, q + 24)[0]; c = struct.unpack_from('<H', b, q + 32)[0]
    m = sum(names.get(struct.unpack_from('<I', b, r + 10 * j + 4)[0]) == sys.argv[2] for j in range(c))
    if b[q:q + 8] == b'.debug$F': f += m        # the frame record the compiler writes for every function; no code or data
    else: n += m
print('references to the copy in its object: %d, and %d in its own frame record (.debug$F)' % (n, f)); sys.exit(n != 0)
PY
diff "$H/emu.txt" "$O/emu.txt" && echo "SAME OUTPUT"
