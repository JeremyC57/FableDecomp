"""hand0.py : the one reader of a kit's HAND0.tsv (main, 2026-12-27). Columns: row, old name, new name, address the names belong to.
A line whose column 4 is empty or the row itself renames the row; any other address names a callee or a datum that the row uses.
own(FOLDER) -> {row: (old, new)}; every(FOLDER) -> [(row, old, new, address)]; other(FOLDER) -> the lines of callees and data. FOLDER = r/KIT.
Command: python3 hand0.py own|other FOLDER prints the lines, tab-separated."""
import os,sys
def every(R):
    p=os.path.join(R,'HAND0.tsv'); out=[]
    for l in open(p,encoding='utf-8',errors='replace') if os.path.exists(p) else []:
        q=l.rstrip('\n').split('\t')
        if len(q)>2 and len(q[0])==8: out.append((q[0],q[1],q[2],q[3].strip().lower() if len(q)>3 and q[3].strip() else q[0]))
    return out
def own(R): return {a:(o,n) for a,o,n,t in every(R) if t==a}
def other(R): return [x for x in every(R) if x[3]!=x[0]]
if __name__=='__main__':
    for x in ([(a,o,n,a) for a,(o,n) in own(sys.argv[2]).items()] if sys.argv[1]=='own' else other(sys.argv[2])): print('\t'.join(x))
