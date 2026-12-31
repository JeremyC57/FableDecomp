"""base.py: shared data. Folder of the scripts = HERE; tree of the head = $W; scratchpad = $S (env1.sh sets both). REST = the two-name addresses no running kit finishes.
Reads pairs.pkl (catalog, own names, who calls what under which name; made by pairs0.py from the census cache, or by setup.py of the pack)."""
import sys,os,csv,json,pickle,collections,re
S=os.environ['S'];HERE=os.path.dirname(os.path.abspath(__file__))+'/';W=os.environ['W'].rstrip('/')+'/'
RUN='''C_NR402_3 C_NHEAD_5 C_NCURE_8 C_WCURE_13 C_NR407_5 C_NHARD_2 C_NIPT2_2 C_NCURE_14 C_NIPT2_1 C_NTEXT_10 C_STRPARSER_1 C_NCURE_18 C_NHARD_4 C_NCURE_2 C_NR402_1 C_CPPFORM_1 C_NGDEL_1 C_NHEAD_3 C_NMIX_11 C_NTEXT_7 C_NMIX_17 C_WCURE_16 C_WSCRIPT_1 C_NENGINE_1 C_NCURE_17 C_NCURE_6 C_NTEXT_8 C_NTEXT_1 C_NTEXT_2 C_NMIX_24 C_NSOUND_2 C_NSOUND_3'''.split()
def rd(p): return list(csv.DictReader(open(p,encoding='utf-8',errors='replace'),delimiter='\t',quoting=3))
KOF=collections.defaultdict(list)
if os.path.exists(HERE+'names.tsv') and not os.path.exists(HERE+'dec.py'):             # the pack: the list is ready made
    OPEN={}; REST=sorted({r['address'] for r in rd(HERE+'ADDR.tsv') if r['kind'] not in 'NL'})
else:
    OPEN={r['target']:r for r in rd(S+'/research/naming_now/OPEN.tsv') if r['status'].startswith('split')}
    KS=json.load(open(S+'/research/naming_now/kit_split.json'))
    for q,v in KS.items():
        for x in v: KOF[x].append(q)
    REST=sorted(x for x in OPEN if not any(q in RUN for q in KOF.get(x,[])))
ent,P,miss,B=pickle.load(open(HERE+'pairs.pkl','rb'))
BYT=collections.defaultdict(lambda:collections.defaultdict(set))
for (s,t),rows in B.items(): BYT[t][s]|=rows
