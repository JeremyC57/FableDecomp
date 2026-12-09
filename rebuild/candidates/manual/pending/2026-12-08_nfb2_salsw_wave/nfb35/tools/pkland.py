#!/usr/bin/env python3
"""pkland.py <run> <after-root> : the landing gate's pk stage (land_check.py stage_pk, gained-copy part R524-1 / NF532-4) on my own
objects: HEAD objects from runwork/<run>_work/lvw_head_ns (pk in the worktree), new objects from lvw_after_ns (pk in the after
sandbox root, i.e. with the run's tables applied), both with the coordinator's command line
    pk_all.py <obj> <addr> --leaf=<self> --tsv --merge-anon --fold-eg
Writes evidence/PKLAND_head_<addr>.tsv, PKLAND_new_<addr>.tsv and prints the findings in land_check's wording."""
import sys, os, glob, subprocess, csv
S = '/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad'
A = S + '/w23/agentNFB35'; W = S + '/w23/wt_BEH69'
run, root = sys.argv[1], sys.argv[2]
R = f'{A}/runs/{run}'; K = f'{A}/runwork/{run}_work'
env = dict(os.environ, PYTHONDONTWRITEBYTECODE='1')
def pk(rt, obj, a, lf):
    e = dict(env, FABLE_ROOT=rt)
    return subprocess.run(['python3', '-I', '-B', f'{rt}/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py', obj, a,
                           f'--leaf={lf}', '--tsv', '--merge-anon', '--fold-eg'], cwd=rt, env=e, capture_output=True, text=True, timeout=900).stdout
bad = []; notes = []
for r in csv.DictReader(open(f'{R}/RESULTS.tsv'), delimiter='\t'):
    a = r['address']
    ho = glob.glob(f'{K}/lvw_head_ns/**/{a}.obj', recursive=True); no = glob.glob(f'{K}/lvw_after_ns/**/{a}.obj', recursive=True)
    if not no: bad.append(f'{a}: no new object'); continue
    t = pk(root, no[0], a, r['new']); open(f'{R}/evidence/PKLAND_new_{a}.tsv', 'w').write(t)
    h = pk(W, ho[0], a, r['old']) if ho else ''; open(f'{R}/evidence/PKLAND_head_{a}.tsv', 'w').write(h)
    if not any(l.startswith(f"# leaf {r['new']}") for l in t.splitlines()): bad.append(f"{a}: `# leaf` line does not name {r['new']}")
    hs = {l.split('\t')[9] for l in h.splitlines() if l.count('\t') >= 9 and not l.startswith('#')}
    for l in t.splitlines():
        f = l.split('\t')
        if l.startswith('#') or len(f) < 10: continue
        if f[9] in hs:
            if f[0].startswith('NEQ'): notes.append(f'{a}: NEQ kept from HEAD (see land_check RN564-2 / debt rules): {l}')
            continue
        if f[0] != 'EQ' and (f[8] == 'y' or f[7] == 'y'): bad.append(f'{a}: gained copy, not EQ, reachable (R524-1): {l}')
        elif f[0] != 'EQ' and f[2] not in ('-', ''): bad.append(f'{a}: gained copy, not EQ, at a table address (NF532-4): {l}')
        elif f[0] != 'EQ': notes.append(f'{a}: gained copy, not EQ, leafref n / reach n (R524-1, may land): {l}')
for n in notes: print('note', n)
print(f'{"FAIL" if bad else "OK"} pk_all --leaf: {len(bad)} finding(s)')
for b in bad: print('     ', b)
