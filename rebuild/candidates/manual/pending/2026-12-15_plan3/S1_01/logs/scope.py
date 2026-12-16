import sys, glob, os, re, collections
K = sys.argv[1]; S = sys.argv[2]; P = sys.argv[3]
def rd(p):
    L=[l.rstrip('\n').split('\t') for l in open(p) if l.strip() and not l.startswith('#')]; h=L[0]; return [dict(zip(h,r+['']*(len(h)-len(r)))) for r in L[1:]]
ident = {r['address'].lower() for r in rd(K+'/I_identity_screen.tsv')} | {l.strip().lower() for l in open(S+'/excl10.txt') if l.strip()}
kx = {}
for k in ('K04','K05','K06','K07'):
    for r in rd(K+'/%s.tsv'%k):
        kx[r['address'].lower()] = k
        for o in r.get('owner_rows','').split(','):
            if o.strip(): kx.setdefault('row:'+o.strip().lower(), k)
two = open(P+'/CENSUS_LINK/TWO_HOMES_TRIAGE.tsv').read().lower()
n1rows = set()
for f in glob.glob(P+'/N1_*/rows.txt')+glob.glob(P+'/N1_*/ROWS.txt'):
    n1rows |= {l.strip().lower() for l in open(f) if l.strip()}
tot = collections.Counter(); per = {}
for f in sorted(glob.glob(K+'/S1_*.tsv')):
    kit = os.path.basename(f)[:-4]; rows = rd(f); c = collections.Counter()
    vftrows = {o.strip() for r in rows if r['family'].startswith('B7') and r['kind'].startswith('vft') for o in r['owner_rows'].split(',')}
    for r in rows:
        a = r['address'].lower(); t = r['target_spelling']; owners = [o.strip().lower() for o in r['owner_rows'].split(',') if o.strip()]
        if a in ident: why = 'identity'
        elif a in kx: why = kx[a]
        elif any(('row:'+o) in kx for o in owners): why = [kx['row:'+o] for o in owners if 'row:'+o in kx][0]
        elif r['family'].startswith('B7') and r['kind'].startswith('vft'): why = 'N1_vft'
        elif any(o in n1rows for o in owners): why = 'N1_kit_row'
        elif a in two: why = 'two_homes'
        elif 'GetDef@' in t or 'GetSubDef@' in t: why = 'N2_GetDef'
        elif r['kind'] != 'std_key_letters' and '@std@@' in t: why = 'N1_STLport'
        elif t.startswith('??_G') or t.startswith('??_E') or any(o in vftrows for o in owners): why = 'vft_coupled'
        else: why = 'in_scope'
        c[why] += 1
    per[kit] = c; tot.update(c)
cols = ['in_scope','N1_vft','N1_STLport','identity','K04','K05','K06','K07','N1_kit_row','two_homes','N2_GetDef','vft_coupled']
print('kit\tlines\t' + '\t'.join(cols))
for kit, c in per.items(): print(kit + '\t' + str(sum(c.values())) + '\t' + '\t'.join(str(c[x]) for x in cols))
print('TOTAL\t' + str(sum(tot.values())) + '\t' + '\t'.join(str(tot[x]) for x in cols))
