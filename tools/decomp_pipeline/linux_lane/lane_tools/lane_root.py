#!/usr/bin/env python3
"""lane_root.py (tools02h, V01-2): the checkout a lane tool WRITES into.

`source $S/wine/env.sh` exports FABLE_ROOT=/home/user/FableDecomp (the shared checkout), so a tool run from a worktree after it, and a
tool that defaulted to that path, wrote the shared rebuild/oracles/reloc_bindings.tsv (V01, 2026-12-15). A writer now takes the git
toplevel of the current directory. FABLE_ROOT may name the same checkout, or a directory that is no git checkout (a scratch copy a test
builds); a FABLE_ROOT that is another checkout is refused unless FABLE_ROOT_FORCE=1.

  write_root(tool)   the root to write into, or exit 2 with the reason"""
import os, subprocess, sys

def toplevel(d=None):
    try: r = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True, cwd=d)
    except (OSError, ValueError): return None
    return os.path.realpath(r.stdout.strip()) if r.returncode == 0 and r.stdout.strip() else None

def write_root(tool):
    top = toplevel(); env = os.environ.get('FABLE_ROOT', '')
    if env:
        e = os.path.realpath(env); etop = toplevel(e) if os.path.isdir(e) else None
        if top and etop and etop != top and os.environ.get('FABLE_ROOT_FORCE') != '1':
            sys.exit('%s: FABLE_ROOT=%s is another checkout than the current directory\'s (%s); refusing to write there. Export '
                     'FABLE_ROOT=%s after sourcing env.sh (it resets FABLE_ROOT to the shared checkout), or set FABLE_ROOT_FORCE=1 to write into '
                     'FABLE_ROOT on purpose.' % (tool, env, top, top))
        if not top or etop != top: return e    # a scratch tree (no git checkout), or forced
    if top: return top
    sys.exit('%s: the current directory is no git checkout and FABLE_ROOT is unset' % tool)
