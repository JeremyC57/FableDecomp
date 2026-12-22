#!/usr/bin/env python3
"""local_models.py KIT_DIR [REF]: class models that a kit's row sources add, against REF (default origin/FullDecomp). Run it from the checkout.
The same reading as account A's shipping check, so a builder sees the stop before the hand-over; the gate itself does not look at this.
STOP (exit 1)  a new local model of a class that has a header in rebuild/include/engine, or one class modelled anew in two or more files:
               use the shared header, or add a guarded opt-in to it.
REVIEW         any other new local model: allowed when the README says why no shared header fits. `also in` names shared headers that define a
               class of this name (nested, namespaced or STLport): look there first.
Two standing exceptions are decided at shipping, not here: template-instance kits with LOCAL_MODEL_CLEANUP.tsv, and the class T of generated link-only rows."""
import collections, glob, os, re, subprocess, sys
PAT = re.compile(r"(?:^|[^A-Za-z0-9_<,])(?:struct|class) +([A-Za-z_][A-Za-z0-9_]*)\s*(?::[^:{;][^{;]*)?\{", re.M)


def models(text): return set(PAT.findall(re.sub(r'//.*', '', text)))


def header_index():
    """{class: headers under rebuild/include that define it}: a nested or namespaced class has no header file of its own name"""
    ix = collections.defaultdict(list)
    for h in sorted(glob.glob('rebuild/include/**/*.h', recursive=True)):
        for c in models(open(h, encoding='utf-8', errors='replace').read()): ix[c].append(h[len('rebuild/include/'):])
    return ix


def main(kit, ref='origin/FullDecomp'):
    root, seen, bad = os.path.join(kit, 'stage'), collections.defaultdict(list), 0
    subprocess.run(['git', 'rev-parse', '-q', '--verify', ref + '^{commit}'], check=True, stdout=subprocess.DEVNULL)
    ix = header_index()
    files = sorted(glob.glob(root + '/rebuild/src/**/*.cpp', recursive=True))
    for f in files:
        rel = os.path.relpath(f, root)
        old = subprocess.run(['git', 'show', f'{ref}:{rel}'], capture_output=True).stdout.decode('utf-8', 'replace')
        for c in sorted(models(open(f, encoding='utf-8', errors='replace').read()) - models(old)):
            h = glob.glob(f'rebuild/include/engine/{c}.h') + glob.glob(f'rebuild/include/engine/*_{c}.h')
            print('STOP  ' if h else 'REVIEW', rel, c, f'has {h[0]}' if h else 'also in ' + ', '.join(ix[c][:3]) if ix[c] else ''); bad |= bool(h); seen[c].append(rel)
    for c, L in seen.items():
        if len(L) > 1: print('STOP  ', c, f'is modelled anew in {len(L)} files'); bad = 1
    print('LOCAL_MODELS', os.path.basename(os.path.normpath(kit)), len(files), 'row sources,', sum(map(len, seen.values())), 'new models,', 'STOP' if bad else 'OK')
    return int(bad)


if __name__ == '__main__': sys.exit(main(*sys.argv[1:]))
