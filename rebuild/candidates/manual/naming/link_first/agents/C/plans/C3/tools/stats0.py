import csv,collections,sys
A=sys.argv[1]
R=[r for r in csv.DictReader(open(A+'/lists/SPELLINGS.tsv'),delimiter='\t',quoting=3) if r['part']=='engine' and int(r['landed_row'],16)<0x9E0000]
print(len(R),len({r['landed_row'] for r in R}))
print(collections.Counter(bool(r['held']) for r in R), sum(int(r['callers']) for r in R))
print(collections.Counter(min(int(r['callers']),9) for r in R))
import random
random.seed(1)
for r in random.sample(R,40): print(r['landed_row'],r['held'],r['callers'],r['rows_that_use_it'][:60],r['callers_outside_the_range'],'\n   L',r['name_of_the_landed_row'][:220],'\n   U',r['name_used'][:220])
