"""opencall.py KIT: reads pm/pt_KIT.out (callkit groups), drops callers that are rows or unwind rows of the kit or of the kits in base.lst, prints OPEN_CALLERS lines"""
import os,re,sys
L=os.environ['L']; K=sys.argv[1]; mine=set()
for k in [K]+(open(L+f'/k/{K}/base.lst').read().split() if os.path.exists(L+f'/k/{K}/base.lst') else []):
    for f in (L+f'/v12/{k}.lst',L+f'/k/{k}/model.tsv',L+f'/k/{k}/HAND.tsv'):
        if os.path.exists(f): mine|=set(re.findall(r'(?m)^([0-9a-f]{8})',open(f).read()))
home=None
for l in open(L+f'/pm/pt_{K}.out',encoding='latin-1'):
    m=re.match(re.escape(K)+r' ([0-9a-f]{8}) (\S+)\s*$',l)
    if m: home=m; continue
    m=re.match(r'\s+(\S+) <- (.*)',l)
    if m and home:
        for c in re.findall(r'[0-9a-f]{8}',m[2]):
            if c not in mine: print('\t'.join([c,home[1],m[1],home[2],'']))
