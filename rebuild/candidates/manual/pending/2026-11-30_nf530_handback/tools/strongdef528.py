#!/usr/bin/env python3
"""strongdef528.py <gained.txt> <rows.txt>: for every gained symbol of a batch row that a landed row names as self/self_leaf, compile-free:
read that landed row's HEAD object (work/<b>/obj_x/<addr>.obj, after job_link compiled it, or work/<b>/obj_w) and say whether it defines
the symbol strong (non-COMDAT section) or pick-any (COMDAT). A strong definer is an expected link duplicate. Uses llvm-readobj."""
import sys, re, subprocess, os
g, rows = sys.argv[1], set(open(sys.argv[2]).read().split()); V = os.path.dirname(os.path.dirname(g))
def kind(obj, sym):
    t = subprocess.run(['llvm-readobj', '--sections', '--symbols', obj], capture_output=True, text=True).stdout
    secs = {}
    for m in re.finditer(r'Section \{\s*Number: (\d+).*?Characteristics \[.*?\]\s*(.*?)\n\s*\]', t, re.S): pass
    comdat = set(int(n) for n, body in re.findall(r'Section \{\s*Number: (\d+)(.*?)\n  \}', t, re.S) if 'IMAGE_SCN_LNK_COMDAT' in body)
    for name, sec in re.findall(r'Symbol \{\s*Name: (\S+)\s*Value: \d+\s*Section: \S+ \((\d+)\)', t):
        if name == sym: return 'pickany' if int(sec) in comdat else 'strong'
    return 'absent'
print(kind(sys.argv[3], sys.argv[4]) if len(sys.argv) > 4 else '')
