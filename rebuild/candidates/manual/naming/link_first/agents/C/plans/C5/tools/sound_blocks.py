#!/usr/bin/env python3
"""sound_blocks.py: the LH sound classes stand in no PDB. Their virtual functions = the interface's (engine/CASoundEmitter.h, engine/CASoundManager.h: names proven there),
every one overridden (the retail tables show an own function in every slot but those of the base). Writes the in-class block of engine/CSoundEmitterLH.h and
engine/CSoundManagerLH.h into blocks/ and appends to blocks/MACROS.tsv, tmp/BLOCKS.tsv. CASoundReceiver / CSoundReceiverLH have no shared header: a new file is proposed."""
import csv, difflib, re, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import blocks as B, slottab as ST
def decls(h, c):
    t = open(B.INC + h, errors='replace').read(); i = t.index('class %s :' % c); t = t[i:t.index('\n};', i)]
    t = re.sub(r'#ifdef FABLE_RETAIL_SOUND_METADATA_WRITE_PASS33.*?#else', '', t, flags=re.S); t = re.sub(r'#ifdef FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER(.*?)#else.*?#endif', r'\1', t, flags=re.S)
    t = re.sub(r'class CAtmosMap \{.*?\};', '', t, flags=re.S); t = re.sub(r'//.*', '', t); return [re.sub(r'\s+', ' ', x) for x in re.findall(r'^[ \t]+(virtual[^;{]*?)\s*(?:=\s*0)?;', t, re.M)]
SW = {'CSoundEmitterLH': ' FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER'}
def retail(tab): return [r for r in csv.DictReader(open(B.T + '/SLOTTAB.tsv'), delimiter='\t') if r['table'] == tab]
def block(c, base, bh, inherit):
    h = 'engine/%s.h' % c; o = open(B.INC + h, errors='replace', newline='').read().replace('\r\n', '\n'); p = B.pin(o); m = 'FABLE_RETAIL_VT_' + c.upper(); D = decls(bh, base); R = retail('??_7%s@@6B@' % c)
    assert len(D) == len(R), (len(D), len(R)); L = []
    for k, (d, r) in enumerate(zip(D, R)):
        if k in inherit: continue
        L.append('    %-125s // slot %d 0x%s' % (d.replace('~' + base, '~' + c) + ';', k, r['fn'].upper()))
    i = re.search(r'^class %s :.*$' % c, p, re.M); a, b = p[:i.end()], p[i.end():]; e = b.index('\n};'); body, rest = b[:e], b[e:]; out = []; hide = False
    for l in body.split('\n'):
        if re.match(r'\s+virtual\b', l) and l.startswith('    virtual') and not hide: out.append('#ifndef ' + m); hide = True
        out.append(l)
        if hide and ';' in l.split('//')[0]: out.append('#endif'); hide = False
    body = '\n'.join(out).replace('#endif\n#ifndef %s\n' % m, ''); fw = ''
    n = a + '\n#ifdef %s\npublic:\n' % m + '\n'.join(L) + '\n#endif' + body + rest
    if os.environ.get('FAULT'): n = n.replace('virtual void StopAllLoops();', '', 1).replace('virtual void StopMusic(unsigned long fadeOutMS);', '', 1)
    open(B.B + '/' + h, 'w').write(n)
    form = 'in-class' + ('' if B.switched_off(n, {m}) == p.strip('\n') else ' NOT ADD-ONLY')
    open(B.B + '/%s.diff' % c, 'w').write('\n'.join(difflib.unified_diff(p.split('\n'), n.split('\n'), 'a/rebuild/include/' + h, 'b/rebuild/include/' + h, lineterm='', n=2)) + '\n')
    for f, x in (('/MACROS.tsv', (c, h, m + SW.get(c, ''))), ('/../tmp/BLOCKS.tsv', (c, h, m + SW.get(c, ''), form, ''))):
        t = [l for l in open(B.B + f) if not l.startswith(c + '\t')]; open(B.B + f, 'w').write(''.join(t) + '\t'.join(x) + '\n')
    print(c, form, len(L))
if __name__ == '__main__':
    block('CSoundEmitterLH', 'CASoundEmitter', 'engine/CASoundEmitter.h', ()); block('CSoundManagerLH', 'CASoundManager', 'engine/CASoundManager.h', (12, 13))
