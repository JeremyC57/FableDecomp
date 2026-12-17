# local_edit.py FILE... : P4B_R7FIX local node-base respell (run from the worktree root). In a row-local STLport model, the private
# `_M_lower_bound` / `_M_upper_bound` declared or defined with a `_Base_ptr` / `_Rb_tree_node_base*` return takes `_Link_type`
# (STLport-4.6.2/stlport/stl/_tree.h:482/495). Writes in place and a copy under $S/p4b/r7fix12/port/<basename>.
import os, re, sys
S = os.environ['S']; port = os.path.join(S, 'p4b/r7fix12/port')
DECL = re.compile(r'(?<![\w:])(?:_Base_ptr|(?:std::)?_Rb_tree_node_base\s*\*)(\s+_M_(?:lower|upper)_bound\s*\()')
DEF = re.compile(r'^(?:typename\s+)?(?:_Rb_tree_node_base\s*\*|(_Rb_tree<[^;{}()]*?>)::_Base_ptr)\s*(_Rb_tree<[^;{}()]*?>)(::_M_(?:lower|upper)_bound\s*\()', re.M)
INST = re.compile(r'(template(?:\s*<>)?\s+)(?:std::)?_Rb_tree_node_base\s*\*\s*((?:[^;{}()]|\n)*?)(::\s*_M_(?:lower|upper)_bound\s*\()')
for f in sys.argv[1:]:
    t = open(f, encoding='utf-8', newline='').read(); n = [0]
    def d(m): n[0] += 1; return 'typename ' + m.group(2) + '::_Link_type ' + m.group(2) + m.group(3)
    t2 = DEF.sub(d, t)
    def i(m): n[0] += 1; q = m.group(2).rstrip(); return m.group(1) + q + '::_Link_type ' + m.group(2) + m.group(3)
    t2 = INST.sub(i, t2)
    def c(m): n[0] += 1; return '_Link_type' + m.group(1)
    t2 = DECL.sub(c, t2)
    print(n[0], f)
    if n[0]:
        open(f, 'w', encoding='utf-8', newline='').write(t2); open(os.path.join(port, os.path.basename(f)), 'w', encoding='utf-8', newline='').write(t2)
