import csv,sys,os
k={}
U=os.environ['KEEP']+'/used/'
for r in csv.DictReader(open(U+'KITS.tsv'),delimiter='\t'):
    if r['kit']==sys.argv[1]: k[r['row']]=r
for g in sys.argv[2:]:
    for r in csv.DictReader(open(U+'TABLE.tsv'),delimiter='\t'):
        if r['row'] in k and r['home'] in k[r['row']]['pairs'].split() and r['group'].startswith(g):
            print('##',r['row'],r['home'],r['group'],'|',r['size_fable'],r['size_copy'],'|',r['used'],'|',r['what_differs'],'| CURE:',r['cure'],'| via',r['reached_by'],'|',r['function'])
