# mk_g02.py EDITS.tsv : seven renames of CSoundEvent members, everywhere they are declared, defined, called or mentioned (run from the tree
# root). CPooledResource (its own header and its `CPooledResource::` definitions in tests) is left as it is.
import re, subprocess, sys
TOK = [('ResetLevel', 'EventStop'), ('SetPlaybackParameter', 'SetUserPitch'), ('ResetPlaybackState', 'EventRelease'), ('QueryAudible', 'QueryPlaying'),
       ('RestartPlayback', 'StopPlayback'), ('IsAudible', 'IsPlaying')]
P9 = [ (re.compile(r'(virtual\s+float\s+)GetGain(\s*\(\s*(?:struct\s+)?CSoundEventManager\s*\*[^,)]*,\s*long\s*\*)'), r'\1GetPosition\2'),
       (re.compile(r'(\bCSoundEvent(?:Group)?::)GetGain(\s*\(\s*(?:struct\s+)?CSoundEventManager\s*\*[^,)]*,\s*long\s*\*)'), r'\1GetPosition\2'),
       (re.compile(r'(->\s*CSoundEvent::)GetGain(\s*\(\s*m\s*,\s*0\s*\))'), r'\1GetPosition\2'),
       (re.compile(r'\?GetGain(@CSoundEvent@@UAEMPAUCSoundEventManager@@PAJ@Z)'), r'?GetPosition\1'),
       (re.compile(r'(//[^\n]*\bCSoundEvent::)GetGain(\(CSoundEventManager\* manager, long\* muted\))'), r'\1GetPosition\2') ]
files = subprocess.run(['grep', '-rlwE', '|'.join(t for t, _ in TOK) + '|GetGain', 'rebuild/src', 'rebuild/tests', 'rebuild/include'], capture_output=True, text=True).stdout.split()
out = []
for f in sorted(files):
    if f.endswith('libpk/CPooledResource.h'): continue
    s = open(f, encoding='utf-8', errors='surrogateescape').read(); t = s; n = []
    assert 'CSoundEvent' in s or not any(re.search(r'\b%s\b' % a, s) for a, _ in TOK), f
    for a, b in TOK:
        t, k = re.subn(r'(?<!CPooledResource::)(?<!was )\b%s\b' % a, b, t)   # `was <old name>` notes keep the old name; n.append(k)
    k9 = 0
    for p, r in P9:
        t, k = p.subn(r, t); k9 += k
    if t != s:
        open(f, 'w', encoding='utf-8', errors='surrogateescape').write(t); out.append((f, n + [k9]))
open(sys.argv[1], 'w').write('file\t' + '\t'.join(a for a, _ in TOK) + '\tGetGain(virtual)\n' + ''.join(f + '\t' + '\t'.join(map(str, n)) + '\n' for f, n in out))
print(len(out), 'files', [sum(n[i] for _, n in out) for i in range(7)])
