"""shapes.py: symbol-shape key and the identifier the generator renames, from a self spelling."""
import re
def demangle_parts(s):
    """(kind, ident, cls) : kind in c_cdecl/c_stdcall/c_fastcall/free/member/ctor/dtor/op ; ident = the identifier token the rename touches."""
    if not s: return ('none', '', '')
    if s.startswith('_') and '@' not in s: return ('c_cdecl', s[1:], '')
    m = re.fullmatch(r'_([A-Za-z_]\w*)@(\d+)', s)
    if m: return ('c_stdcall', m.group(1), '')
    m = re.fullmatch(r'@([A-Za-z_]\w*)@(\d+)', s)
    if m: return ('c_fastcall', m.group(1), '')
    if not s.startswith('?'): return ('other', '', '')
    m = re.match(r'\?\?([0-9A-Z_]{1,2}?)([A-Za-z_]\w*)@@', s)
    if s.startswith('??') and not s.startswith('??$') and not s.startswith('??_'):
        op = s[2]
        cls = re.match(r'\?\?.([A-Za-z_]\w*)@@', s)
        if cls:
            return ({'0': 'ctor', '1': 'dtor'}.get(op, 'op'), cls.group(1), cls.group(1))
        return ('other', '', '')
    m = re.match(r'\?([A-Za-z_]\w*)@@(Y.)', s)
    if m: return ('free_' + {'YI': 'fastcall', 'YA': 'cdecl', 'YG': 'stdcall'}.get(m.group(2), m.group(2)), m.group(1), '')
    m = re.match(r'\?([A-Za-z_]\w*)@([A-Za-z_]\w*)@@([A-Z])', s)
    if m:
        virt = m.group(3) in 'EFMNUVW'
        return ('vmember' if virt else ('smember' if m.group(3) in 'CDKLST' else 'member'), m.group(1), m.group(2))
    return ('other', '', '')
def shape_key(s):
    k, ident, cls = demangle_parts(s)
    if k in ('member', 'vmember', 'smember', 'ctor', 'dtor', 'op'): return k + (':T' if cls == 'T' else '')
    return k
