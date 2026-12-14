# mk_g03.py : CPooledResource slots 1, 3, 4 take the names CSoundEvent and CSoundEventGroup carry since g02 (run from the tree root).
import re, subprocess
T = [('ResetLevel', 'EventStop'), ('SetPlaybackParameter', 'SetUserPitch'), ('ResetPlaybackState', 'EventRelease')]
files = subprocess.run(['grep', '-rlwE', '|'.join(a for a, _ in T), 'rebuild/src', 'rebuild/tests', 'rebuild/include'], capture_output=True, text=True).stdout.split()
n = 0
for f in sorted(files):
    s = open(f, encoding='utf-8', errors='surrogateescape').read(); t = s
    for a, b in T:
        t = re.sub(r'(?<!was )(?<!Was )\b%s\b' % a, b, t)   # `was <old name>` notes of g02 keep the old name
    if t != s: open(f, 'w', encoding='utf-8', errors='surrogateescape').write(t); n += 1
print(n, 'files')
