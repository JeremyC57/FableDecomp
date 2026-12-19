#!/usr/bin/env python3
"""p5cfg.py: the settings of pipeline5, read from environment variables with defaults relative to the repo (README.md, Settings).

Imported by every pipeline5 tool. As a command:
  p5cfg.py show                  print the settings as they resolve now
  p5cfg.py guard [--scratch-ok]  the reset guard: exit 0 when FABLE_ROOT may be reset by the tools (see guard() below)
  p5cfg.py sh                    print `export NAME=value` lines (the shell tools eval this)
"""
import os, sys, subprocess, shlex

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS_REPO = os.path.abspath(os.environ.get('FABLE_TOOLS_REPO') or os.path.join(HERE, *(['..'] * 5)))  # LF1 private copy     # <repo>/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5
E = os.environ.get

# PLAN6 producers: P1 = PLAN5 lane A units, P2 = lane C, P3 = lane B, CODEX = Codex (plan6/queue/<producer>.tsv). The PLAN5 letters
# A / B / C are accepted as aliases (A -> P1, C -> P2, B -> P3). PLAN5_LANE is the letter DECISIONS.tsv, SHARED_ROWS and assign/ use.
PRODUCERS = {'P1': 'A', 'P2': 'C', 'P3': 'B', 'CODEX': 'CODEX'}
_raw = (E('FABLE_LANE') or 'P1').upper()
LANE = {'A': 'P1', 'C': 'P2', 'B': 'P3'}.get(_raw, _raw)
if LANE not in PRODUCERS: raise SystemExit('p5cfg: FABLE_LANE %r is not one of P1 P2 P3 CODEX (or A B C)' % _raw)
PLAN5_LANE = PRODUCERS[LANE]
# PLAN7 (2026-12-18): two Claude producers cover the three Claude lanes. FABLE_LANE_ALSO names further Claude producers (P1 P2 P3, or
# A B C) whose records, RESERVED lines and SHARED_ROWS lanes count as this producer's own in reserved.py. Units still come from the
# producer's PLAN7 queue; work in flight in the other producer travels through FABLE_PAUSE_FILES (its inflight file) and the pending scan.
ALSO = [{'A': 'P1', 'C': 'P2', 'B': 'P3'}.get(x, x) for x in (E('FABLE_LANE_ALSO') or '').upper().replace(',', ' ').split()]
for _x in ALSO:
    # owner 2026-12-19: Codex is unavailable, so a Claude producer may name CODEX here and take Codex's records and RESERVED lines as its own
    if _x not in ('P1', 'P2', 'P3', 'CODEX') or LANE == 'CODEX': raise SystemExit('p5cfg: FABLE_LANE_ALSO %r: only P1 P2 P3 CODEX, and not for CODEX' % _x)
MINE = [LANE] + [x for x in ALSO if x != LANE]
MINE5 = {PRODUCERS[x] for x in MINE}
ROOT = os.path.abspath(E('FABLE_ROOT') or TOOLS_REPO)                # the worktree the tools read, edit and reset
WORK = os.path.abspath(E('FABLE_P5_WORK') or os.path.join(TOOLS_REPO, 'work', 'pipeline5'))   # caches, kit work, gate logs (work/ is gitignored)
KITS_OUT = os.path.abspath(E('FABLE_KITS_OUT') or os.path.join(WORK, 'kits'))
_CL = ('rebuild/candidates/manual/pending/2026-12-18_autoport', 'PL_')    # the Claude producers' pipeline kits (use distinct --tag values)
_LD = {'P1': _CL, 'P2': _CL, 'P3': _CL, 'CODEX': ('rebuild/candidates/manual/pending/2026-12-17_codex_plan5', 'CX_')}
PENDING = (E('FABLE_PENDING') or _LD[LANE][0]).strip('/')
PREFIX = E('FABLE_KIT_PREFIX') or _LD[LANE][1]
GATE_SLOT = E('FABLE_GATE_SLOT') or ''                               # optional wrapper: bash $FABLE_GATE_SLOT <gate script> <KIT>
CENSUS = os.path.abspath(E('FABLE_CENSUS_CACHE') or os.path.join(WORK, 'census_cache'))
PAUSE_FILES = (E('FABLE_PAUSE_FILES') or '').split()                 # optional: files whose 0x00xxxxxx addresses are in flight elsewhere
_SCAN = ('rebuild/candidates/manual/pending/2026-12-15_plan3 rebuild/candidates/manual/pending/2026-12-17_codex_plan5 '
         'rebuild/candidates/manual/pending/2026-12-18_autoport rebuild/candidates/manual/pending/2026-12-18_auth11')
PENDING_SCAN = list(dict.fromkeys((E('FABLE_PENDING_SCAN') or _SCAN).split() + [PENDING]))
EXE = E('FABLE_EXE') or ''
VC71_ENV = E('FABLE_VC71_ENV') or ''
REMOTE = E('FABLE_REMOTE') or 'origin'
BRANCH = E('FABLE_BRANCH') or 'FullDecomp'
SCRATCH_OK = E('FABLE_SCRATCH_OK') == '1'
P5 = os.path.join(ROOT, 'rebuild/candidates/manual/naming/plan5')
QUEUE = os.path.join(ROOT, 'rebuild/candidates/manual/naming/plan6/queue')
def queue_file(producer): return os.path.join(QUEUE, ('codex' if producer == 'CODEX' else producer) + '.tsv')

def exports():
    """What the shell tools and subprocesses need, as a dict (S defaults to WORK: land_check.sh refuses to run without it)."""
    return dict(FABLE_LANE=LANE, FABLE_LANE_ALSO=' '.join(ALSO), FABLE_ROOT=ROOT, FABLE_P5_WORK=WORK, FABLE_KITS_OUT=KITS_OUT, FABLE_PENDING=PENDING, FABLE_KIT_PREFIX=PREFIX,
                FABLE_CENSUS_CACHE=CENSUS, CENSUS_CACHE=E('CENSUS_CACHE') or CENSUS, FABLE_GATE_SLOT=GATE_SLOT, FABLE_EXE=EXE,
                FABLE_VC71_ENV=VC71_ENV, FABLE_REMOTE=REMOTE, FABLE_BRANCH=BRANCH, FABLE_PAUSE_FILES=' '.join(PAUSE_FILES),
                FABLE_PENDING_SCAN=' '.join(PENDING_SCAN), FABLE_SCRATCH_OK='1' if SCRATCH_OK else '', S=E('S') or WORK)

def export_env():
    os.environ.update(exports())

def _git(*a):
    return subprocess.run(['git', '-C', ROOT] + list(a), capture_output=True, text=True)

def guard(scratch_ok=None):
    """None when FABLE_ROOT may be reset, else the reason. The tools reset the tree (checkout -- ., clean of the pending folder, detach at
    the fetched branch tip), so the first time a tree is used it must be clean (no tracked change, no untracked file outside .gitignore)
    and a linked worktree (`git worktree add`). A tree that passed once carries the marker <git dir>/pipeline5_scratch and is accepted
    from then on (the tools' own leftovers are expected there). The main clone is refused on every run without --scratch-ok /
    FABLE_SCRATCH_OK=1; with it, the same clean-first-then-marker rule applies."""
    scratch_ok = SCRATCH_OK if scratch_ok is None else scratch_ok
    gd = _git('rev-parse', '--absolute-git-dir')
    if gd.returncode: return 'FABLE_ROOT %s is not a git checkout' % ROOT
    gd = gd.stdout.strip(); mark = os.path.join(gd, 'pipeline5_scratch')
    common = os.path.abspath(os.path.join(ROOT, _git('rev-parse', '--git-common-dir').stdout.strip()))
    if os.path.realpath(common) == os.path.realpath(gd) and not scratch_ok:      # the main clone: the flag is needed on every run
        return ('FABLE_ROOT %s is the main clone; the tools reset it. Make a scratch worktree (git worktree add --detach <dir> %s/%s) '
                'and point FABLE_ROOT at it, or pass --scratch-ok' % (ROOT, REMOTE, BRANCH))
    if os.path.exists(mark): return None
    st = _git('status', '--porcelain')
    if st.stdout.strip():
        return 'FABLE_ROOT %s has uncommitted changes (%d lines of git status); the tools would discard them' % (ROOT, len(st.stdout.splitlines()))
    open(mark, 'w').write('pipeline5 may reset this tree\n'); return None

def require_guard(scratch_ok=None):
    g = guard(scratch_ok)
    if g: raise SystemExit('pipeline5 guard: ' + g)

if __name__ == '__main__':
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'show'
    if cmd == 'guard':
        g = guard(True if '--scratch-ok' in sys.argv else None); print('GUARD_OK' if not g else 'GUARD_REFUSED ' + g); sys.exit(1 if g else 0)
    if cmd == 'sh':
        for k, v in exports().items(): print('export %s=%s' % (k, shlex.quote(v)))
        sys.exit(0)
    for k, v in exports().items(): print('%s=%s' % (k, v))
