#!/usr/bin/env python3
"""gen_hdrhome.py ADDR OWNER SYMBOL OUT : HDRHOME candidate row: HEAD row's comment head (Leaf respelt) + the owner's leading
preprocessor block (opt-ins and includes, owner pragmas dropped) + the row's own optimize pragmas after the includes + a home emitter:
explicit instantiation for template symbols, address-of scaffolding helper otherwise. ctor/dtor shapes are refused (exit 3)."""
import sys, glob, re, subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_mc1'
a, o, sym, out = sys.argv[1:5]
row = open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp' % a)[0]).read().splitlines()
own = open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp' % o)[0]).read().splitlines()
dem = subprocess.run(['llvm-undname', sym], capture_output=True, text=True).stdout.splitlines()[1].strip()
if sym.startswith(('??0', '??1', '??_G', '??_E', '??_D')): print('REFUSE ctor/dtor', dem); sys.exit(3)
head = []
for l in row:
    if l.startswith('//'): head.append(l)
    else: break
head = [l for l in head if not re.match(r'//\s*Leaf:', l)]
leafline = '// Leaf: ' + sym
ins = 1 if head else 0
head.insert(ins, leafline)
pre = []
for l in own:
    s = l.strip()
    if not s or s.startswith('//'): continue
    if s.startswith('#'):
        if s.startswith('#pragma'): continue
        pre.append(l); continue
    break
# balance #if/#endif in the copied block
depth = 0
for l in pre:
    if re.match(r'\s*#\s*if', l): depth += 1
    if re.match(r'\s*#\s*endif', l): depth -= 1
pre += ['#endif'] * max(depth, 0)
prag = [l for l in row if l.startswith('#pragma optimize') or l.startswith('#pragma inline')]
d = re.sub(r'^(public|protected|private): ', '', dem)
d = re.sub(r'\b(static|virtual) ', '', d)
templ = sym.startswith('??$') or '?$' in sym.split('@@')[0] or re.match(r'\?[^@]+@\?\$', sym)
if templ:
    emit = ['', '// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x%s is.' % a.upper(),
            'template ' + d + ';']
else:
    m = re.match(r'(.*?) (__thiscall|__cdecl|__fastcall|__stdcall) ((?:[\w<>,:* ]+::)?)(operator\(\)|operator[^(]+|[~\w]+)\((.*)\)( const)?$', d)
    if not m: print('NOPARSE', d); sys.exit(4)
    ret, cc, scope, name, args, cst = m.groups()
    scope = scope[:-2] if scope else ''
    nm = re.sub(r'\W', '', name.replace('operator', 'Operator'))
    if scope and cc == '__thiscall':
        sig = '%s (%s::* Reference%s())(%s)%s' % (ret, scope, nm, args, cst or '')
    else:
        sig = '%s (%s* Reference%s())(%s)' % (ret, cc, nm, args)
    emit = ['', 'namespace {',
            '// Fidelity: scaffolding, not retail: takes the address of the shared header\'s inline %s so this object emits it out of' % (scope + '::' + name if scope else name),
            '// line as a pick-any COMDAT (retail 0x%s is that out-of-line copy). Internal to this TU; never called.' % a.upper(),
            sig, '{', '    return &%s;' % (scope + '::' + name if scope else name), '}', '}']
open(out, 'w').write('\n'.join(head + pre + prag + emit) + '\n')
print('OK', 'templ' if templ else 'addr', dem)
