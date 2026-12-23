"""census2.py: the same census for addresses that get a new name but are not in the lists (companion names and the like); appends to CENSUS.tsv"""
import sys; sys.argv=['x']
import census as c, pickle, multiprocessing as mp
E,fb,CD,SC,VS,RN=pickle.load(open(c.ME+'/work/edits.pkl','rb'))
new={a for a in RN if a not in c.TG}
print(len(new),sorted(new)[:40])
if __name__=='__main__':
    c.TG=new; c.NM=set()
    objs=c.U.setup(c.LP+'/obj',c.LP+'/rows.tsv',c.LP+'/self.tsv',c.S+'/dl/game/Fable The Lost Chapters/Fable.exe',None); n=0
    with mp.get_context('fork').Pool(1) as pool, open(c.ME+'/work/CENSUS2.tsv','w') as f:
        for r in pool.imap(c.one,objs,chunksize=200):
            for x in r: f.write('\t'.join(x)+'\n'); n+=1
    print('done',n)
