# src_edit.py FILE... : P4B_R7FIX source respell (run from the worktree root): an explicit instantiation / specialization of
# _M_lower_bound / _M_upper_bound spelt with the `_Rb_tree_node_base*` return takes `<tree>::_Link_type` (STLport-4.6.2 _tree.h:482/495).
# Writes the edited text in place and a copy under $S/p4b/r7fix/port/<basename>.
import os, re, sys
S = os.environ['S']; port = os.path.join(S, 'p4b/r7fix/port'); os.makedirs(port, exist_ok=True)
RX = re.compile(r'(template(?:\s*<>)?\s+)(?:std::)?_Rb_tree_node_base\s*\*\s*((?:[^;{}()]|\n)*?)(::\s*_M_(?:lower|upper)_bound\s*\()')
for f in sys.argv[1:]:
    t = open(f, encoding='utf-8', newline='').read()
    n = [0]
    def rep(m):
        n[0] += 1; q = m.group(2).rstrip()
        return m.group(1) + q + '::_Link_type ' + m.group(2) + m.group(3)
    t2 = RX.sub(rep, t)
    print(n[0], f)
    if n[0]:
        open(f, 'w', encoding='utf-8', newline='').write(t2); open(os.path.join(port, os.path.basename(f)), 'w', encoding='utf-8', newline='').write(t2)
