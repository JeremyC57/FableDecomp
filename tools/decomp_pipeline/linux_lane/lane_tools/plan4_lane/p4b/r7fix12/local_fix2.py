# local_fix2.py FILE... : second pass of the P4B_R7FIX local respell. (1) a row-local _Rb_tree with no `_Link_type` typedef gets STLport's
# `typedef _Rb_tree_node<_Value>* _Link_type;` just before its first `_Link_type _M_*_bound` declaration; (2) an out-of-line bound
# whose last-node local is a `_Base_ptr` returns it as `static_cast<_Link_type>(__y)` (offset-0 base: no code).
import os, re, sys
S = os.environ['S']; port = os.path.join(S, 'p4b/r7fix12/port')
for f in sys.argv[1:]:
    t = open(f, encoding='utf-8', newline='').read(); o = t; notes = []
    c = re.search(r'^(?:template\s*<[^>]*>\s*)?class _Rb_tree\b[^;{]*\{', t, re.M)
    if c:
        end = t.find('\n};', c.end())
        body = t[c.end():end]
        if not re.search(r'typedef[^;]*\b_Link_type\s*;', body):
            m = re.search(r'^([ \t]*)_Link_type\s+_M_(?:lower|upper)_bound\s*\(', body, re.M)
            if m:
                ins = m.group(1) + 'typedef _Rb_tree_node<_Value>* _Link_type;   // STLport-4.6.2 _tree.h (P4B_R7FIX)\n'
                t = t[:c.end() + m.start()] + ins + t[c.end() + m.start():]; notes.append('typedef')
    for d in list(re.finditer(r'^typename (_Rb_tree<[^;{}()]*?>)::_Link_type \1::_M_(?:lower|upper)_bound\s*\([^)]*\)\s*const\s*\{', t, re.M)):
        pass
    out = []; pos = 0
    for d in re.finditer(r'^typename (_Rb_tree<[^;{}()]*?>)::_Link_type \1::_M_(?:lower|upper)_bound\s*\([^)]*\)\s*const\s*\{', t, re.M):
        e = t.find('\n}', d.end()); seg = t[d.end():e]
        if re.search(r'_Base_ptr\s+__y\b', seg) and 'return __y;' in seg:
            seg = seg.replace('return __y;', 'return static_cast<_Link_type>(__y);'); notes.append('cast')
        out.append(t[pos:d.end()]); out.append(seg); pos = e
    out.append(t[pos:]); t = ''.join(out)
    print(','.join(notes) or '-', f)
    if t != o:
        open(f, 'w', encoding='utf-8', newline='').write(t); open(os.path.join(port, os.path.basename(f)), 'w', encoding='utf-8', newline='').write(t)
