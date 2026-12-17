#!/usr/bin/env python3
"""placeholder_gate.py: refuse a kit that adds a placeholder identifier HEAD lacks (PLAN5 section 5.1, the audit pass).

CLAUDE.md bans placeholder names in landed code (`VirtualNN_<addr>`, `Unproven...`); Codex pass 33's largest refusal class was
STANDIN_TO_STANDIN (a stand-in name respelled into another stand-in). This check runs on the staged text before any compile:
the placeholder identifiers of every staged file (code only; `//` comments are ignored) must be a subset of the placeholder
identifiers in the HEAD text of the files the kit replaces or deletes, or already exist somewhere under rebuild/ at HEAD (a thin row
or a copied model carries existing debt; it does not invent a new placeholder). A kit that must add one (it never should for a naming kit)
lists each as `identifier<TAB>reason` in PLACEHOLDER_OK.tsv in the kit folder.

Usage (repo root, after land_check step 1 copied the staged files): python3 placeholder_gate.py KIT_DIR
Exit 1 with one `NEW_PLACEHOLDER <path> <identifier>` line each when the check fails.
"""
import csv, os, re, subprocess, sys

PAT = re.compile(r'\b(Unproven[A-Za-z0-9_]*|CUnproven[A-Za-z0-9_]*|CClass_[0-9a-fA-F]{8}|CObject_[0-9a-fA-F]{8}|'
                 r'Virtual[0-9]+_[0-9a-fA-F]+|sub_[0-9a-fA-F]{6,8}|FUN_[0-9a-fA-F]{6,8}|DAT_[0-9a-fA-F]{6,8}|'
                 r'field_(?:0x)?[0-9a-fA-F]+|Unk_(?:0x)?[0-9a-fA-F]+|unk_[0-9a-fA-F]+|var_[0-9a-fA-F]+)\b')


def ids(text):
    out = set()
    for line in text.splitlines():
        out |= set(PAT.findall(line.split('//')[0]))
    return out


def head_text(p):
    r = subprocess.run(['git', 'show', 'HEAD:' + p], capture_output=True)
    return r.stdout.decode('utf-8', 'replace') if r.returncode == 0 else ''


def main():
    kit = sys.argv[1]
    rows = list(csv.reader(open(os.path.join(kit, 'FILES.tsv')), delimiter='\t'))[1:]
    ok = set()
    okf = os.path.join(kit, 'PLACEHOLDER_OK.tsv')
    if os.path.isfile(okf):
        ok = {l.split('\t')[0].strip() for l in open(okf) if l.strip() and not l.startswith('identifier')}
    base, staged = set(), []
    for r in rows:
        p, kind = r[0], (r[4] if len(r) > 4 else '')
        if kind in ('replace', 'delete'): base |= ids(head_text(p))
        if kind != 'delete' and os.path.isfile(p) and p.endswith(('.cpp', '.c', '.h', '.inl', '.hpp')): staged.append(p)
    cand = []
    for p in staged:
        for i in sorted(ids(open(p, encoding='utf-8', errors='replace').read()) - base - ok): cand.append((p, i))
    known = set()
    if cand:
        r = subprocess.run(['git', 'grep', '-h', '-o', '-w', '-F'] + sum((['-e', i] for i in sorted({i for _, i in cand})), []) +
                           ['HEAD', '--', 'rebuild/'], capture_output=True)
        known = {l.split(':', 1)[-1].strip() for l in r.stdout.decode('utf-8', 'replace').splitlines()}
    bad = [(p, i) for p, i in cand if i not in known]
    for p, i in bad: print('NEW_PLACEHOLDER\t%s\t%s' % (p, i))
    print('placeholder_gate: %d staged files, %d new placeholder identifiers' % (len(staged), len(bad)))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
