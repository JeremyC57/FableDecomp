# cachemiss.py REF ROWFILE...: rows whose source at REF has no entry in the shared census cache
import sys,os,re,subprocess,hashlib
sys.path.insert(0,os.environ['N']); import census_pairs as CP; os.chdir(os.environ['W']); ent=CP.catalog('.'); C=os.environ['S']+'/census/cache'
for f in sys.argv[2:]:
    R=sorted(set(re.findall(r'\b00[0-9a-f]{6}\b',open(f).read()))); m=[]
    for a in R:
        b=subprocess.run(['git','show',f"{sys.argv[1]}:rebuild/src/compiled/{ent[a]['Source']}"],capture_output=True).stdout
        if not os.path.exists(f'{C}/{a}.{hashlib.sha1(b).hexdigest()}.tsv'): m.append(a)
    print(os.path.basename(f),len(R),'missing',len(m),' '.join(m[:8]))
