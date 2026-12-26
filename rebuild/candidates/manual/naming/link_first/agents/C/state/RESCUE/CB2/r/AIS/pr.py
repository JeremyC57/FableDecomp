import sys
M=sys.argv[1]; D=dict(M=M,WHAT={}); exec(open(M+'rd.py').read(),D)
print(D.get('TITLE')); print(D['SUBJECT']); print(D['BODY']); print('PROBLEM',D['PROBLEM']); print('OPEN',D['OPEN']); print('COM',D['COMMENTS']); print('TESTS',D.get('TESTS'))
for i in D['ITEMS']: print('-',i[:900])
