# rec.py <addr>...: tracker record summary (status, self, pdb spelling, spellings) from x/trk_before/rec.json (or $REC)
import json,sys,os
d=json.load(open(os.environ.get("REC",os.environ["S"]+"/w23/agentDEF50/x/trk_before/rec.json")))
for a in sys.argv[1:]:
    r=d.get(a.lower())
    if not r: print(a,"-"); continue
    print(f"{a} {r['status']} fix={r.get('fix')} self={r['self_leaf']} pdb={r['pdb_spelling'] or '-'} cat={r['catalog']}\n   spellings: {r['spellings'][:400]}")
