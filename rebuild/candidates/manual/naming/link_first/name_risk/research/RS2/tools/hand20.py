"""hand20.py: 20 random entries of SLOTS.tsv: the slot's place in Fable.exe (log/slotref.py, not my reader), first bytes, landed name, proven name"""
import csv,random,pickle,subprocess,os,re
S=os.environ['S']; random.seed(20261223)
r=list(csv.DictReader(open('SLOTS.tsv',errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE)); db=pickle.load(open('work/db.pkl','rb')); tr=pickle.load(open('work/truth.pkl','rb'))
r=[x for x in r if len(db['tables'].get(x['table'],{'addr':[]})['addr'])==1]; P=random.sample(r,20)
o=subprocess.run(['python3',S+'/log/slotref.py',S+'/dl/game/Fable The Lost Chapters/Fable.exe']+[x['retail_address'] for x in P],capture_output=True,text=True).stdout.split('\n')
for x in P:
    ta=int(db['tables'][x['table']]['addr'][0],16); at=ta+int(x['offset'],16); l=next(q for q in o if q.startswith('0x%x '%int(x['retail_address'],16)))
    s=tr[x['table']]['slots'][int(x['offset'],16)//4]
    print("0x%x'"%at in l, s[0]==x['retail_address'], x['table'][:60], '+'+x['offset'], x['retail_address'], '| landed',s[1],'| proven',s[2],s[3],'|',l.split('bytes')[-1][:24])
