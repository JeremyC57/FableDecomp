"""reasons.py: logs/tests_unnoticed.tsv, one line a place, from join.py, reach.tsv and the reasons below (written after looking at the instructions)"""
exec(open('join.py').read())
S_='the wrong value or the missing instruction gives the same result';D_='the value is written again before it is read, or never read';N_='no case of the test comes to this instruction';C_='not covered: the cases do not tell the difference'
BIT=(S_,'the wrong mask asks for one more presence bit; the things of the test have both or none, and the map is then asked for the right component')
KIND=(S_,'the presence bit has said that the component is there, so the entry found is the right one and passes both limits')
AT=(S_,'the last argument (whether the place is the end) only decides about the elements behind the place, and there are none')
TREE=(S_,'the wrong place only is a wrong hint: insert_unique with a hint finds the right place or the entry that is there')
BUF=(S_,'the wrong shift asks for twice the room; what goes into it is the same')
SIGN=(S_,'the sign of a length divided by 6, 12 or 20: the length is not negative, so the bits shifted down are 0')
LISTHEAD=(D_,'the head of a list or tree just before its memory is given back')
FILL=(S_,'a filler instruction before a loop; the register gets a new value before it is read')
FIRST=(S_,'the stack word has this value already')
START=(D_,'a start value; what is found or made is written over it before it is read')
R={
'005a30a1':{'2d':START,'2b2':(S_,'the answer of the || as a byte that is only asked for zero, and the pattern in the stack is not zero'),'2dd':(D_,'the pointer is cleared after its reference is given back; the next pass writes a new one'),'17c':(S_,'the wrong mask asks for the bits 1 and 2 of the flag word; the first is clear here'),'2bc':(S_,'the wrong mask asks for the bits 1 and 8 of the flag word; the first is clear here')},
'005a8c66':{'13':START,'36':START,'290':(S_,'the answer of the && as a byte that is only asked for zero, and the pattern in the stack is not zero'),'631':START,'843':(S_,'a pointer against 0 or against 1: it is never 1'),'486':(C_,'the number goes into a text that the function builds and never uses, as in Fable.exe; the log shows no such text')},
'005b690b':{'b6':(S_,'the stack word holds the head of the map already from the call before')},
'005c2831':{'6d':(S_,'the null pointer for the distance type, which __copy_backward does not read')},
'005c552c':{'a':START,'131':(D_,'the pointer is cleared after its reference is given back; it is not read again'),'d5':(C_,'the start value of a definition pointer; the stand-in of GetSubDef writes it in every case')},
'005c7452':{'97':START,'14b':(D_,'the pointer is cleared after its reference is given back; the word is used for the rounded number next'),'c0':(C_,'the length is only compared with 0; a vector with one entry would tell')},
'005cacb9':{'4c4':(S_,'a pointer against 0 or against 1: it is never 1')},
'005d8978':{'78':(S_,'the answer as a byte that is only asked for zero, and the pattern in the stack is not zero')},
'005e9760':dict.fromkeys(('7','1e','23','30'),TREE),'00618be0':dict.fromkeys(('7','1e','23','30'),TREE),'00618de0':dict.fromkeys(('7','1e','23','30'),TREE),
'005eea9b':{'71':START},
'005eede2':{'9e':(D_,'the next instruction writes the new pointer over it')},
'005f1b10':{'1762':(D_,'the counted pointer is emptied before ShareData, which writes both words'),'9d6':(C_,'the log is the same with the neighbouring member'),'19b9':(C_,'the log is the same with the neighbouring member')},
'005f4b30':{'25':(S_,'-1 or -2 for "nothing found": the loop runs up to it from 0 and does not start for either')},
'005f64dd':{'d7':(S_,'the level is a multiple of the row length in every case, so nothing is added; with another level Fable.exe itself reads behind the end of the list'),'94':(S_,'the old level against 0 or against 1: it is a multiple of the row length and never 1'),'e1':(S_,'the old value of the word is 0 or even here')},
'005f694d':{'34':(C_,'the length is only compared with 0; a list with one entry would tell'),'8e':(C_,'the length is only compared with 0; a list with one entry would tell'),'26':(C_,'the list was just emptied, and the wrong member is no list with entries')},
'005f91e5':{'11':(S_,'the byte is only read when the tree is empty, and then only asked for zero')},
'00600b60':{'12':FIRST,'d4':(D_,'the list head is written again by the list constructor in the called function'),'167':FIRST,'1d4':LISTHEAD,'1d7':LISTHEAD,'370':(C_,'the state of the component is 0 before'),'494':(C_,'the state of the component is 0 before'),'133':BIT,'110':(C_,'the log is the same with the neighbouring member')},
'00607330':{'1ef':LISTHEAD,'1f9':LISTHEAD,'383':(S_,'the answer as a byte that is written again before it is asked'),'49a':(C_,'the backward pointer of an empty list; the stand-in for the called function walks forward only'),'4b4':(D_,'the word gets the new list head a few instructions later'),'4c4':(C_,'the backward pointer of an empty list; the stand-in for the called function walks forward only'),'63d':START,'6ea':START,'703':START,'8ad':START,'1ede':START,'224e':(C_,'the backward pointer of an empty list; the stand-in for the called function walks forward only'),'225c':(D_,'the word gets the new list head a few instructions later'),'226c':(C_,'the backward pointer of an empty list; the stand-in for the called function walks forward only'),'22a9':LISTHEAD,'22ac':LISTHEAD,'2342':LISTHEAD,'234c':LISTHEAD,'2356':LISTHEAD,'256':SIGN,'1d9c':SIGN,'267':(C_,'the capacity stands behind the end; both are the same in the test')},
'00621a20':{'ce':AT,'11a':BIT,'13d':KIND,'17f':BIT,'1a2':(S_,'the search by halves takes one entry less off and ends at the same entry'),'1b9':KIND,'187':(S_,'the wrong begin lies far below the map; the search by halves still ends at the same entry')},
'00627400':{'167':(C_,'the backward pointer of an empty list; the stand-in for the called function walks forward only'),'ce':(C_,'the last bit of the 1.0 is lost in the text of the log')},
'0063fd40':{'268':(S_,'with nothing behind the part that is taken out the other way moves nothing'),'b7':(S_,'the stack word is only read for the next row of cells, where it has the same value'),'ec':(C_,'the number that is multiplied is 0 in the cases'),'261':(S_,'the value is compared with itself: the two are always equal')},
'0064a639':{'8c':(C_,'the byte is 0 before'),'149':FIRST,'2cd':(C_,'the length is only compared with 0; a list with one entry would tell')},
'0064db2b':{'34':START,'189':(S_,'the old value of the word is 0 or even here'),'20c':(S_,'a pointer against 0 or against 1: it is never 1')},
'00656202':{'5':(S_,'the null pointer for the distance type, which __copy does not read')},
'0065935e':{'f':(S_,'the push that makes room for the word has put the same register there')},
'0065c2d0':{'11':(S_,'the push that makes room for the word has put the same register there'),'8f':(C_,'the fines are even in the test, so that keeping their last bit gives 0 too')},
'00659800':{'5c':START,'2e1':FIRST,'2f7':(D_,'a copy of three words writes it before it is read'),'2fd':(D_,'a copy of three words writes it before it is read'),'34a':(C_,'the comparison comes out the same way in every case'),'ea':(C_,'the height of the place is not told by the log'),'154':(C_,'the height of the place is not told by the log')},
'0065cb6b':{'e0':KIND},
'00707b10':{'45':(S_,'a length in bytes that is divisible by 8: its last bit is 0'),'e0':BUF,'e5':SIGN,'f3':BUF,'162':AT,'3':(C_,'the end and the capacity of the vector are the same in the test'),'4d':FILL,'1f2':(C_,'the end and the capacity of the vector are the same in the test')},
'0077d5b0':{'241':(C_,'the card looked for hangs first, or none is there'),'342':(C_,'equal texts are the same object in the test, and different ones are rejected either way'),'9c':(D_,'AddData writes over the bytes of the event'),'220':(C_,'the card looked for stands in the first half'),'2f9':BIT,'3ba':BIT,'344':(C_,'equal texts are the same object in the test, and different ones are rejected either way'),'47f':(S_,'the room was reserved before; the end is neither the capacity nor the neighbouring member')},
'0078809b':{'60':(S_,'the reference is added and given back at once')},
'007ce1f0':{'7d':AT},'0080cc40':{'6d':AT},'009710d0':{'b5':AT,'6d':FILL},'00970f30':{'17e':(S_,'giving back the null pointer does nothing, and the list is empty where memory would stay'),'110':AT,'18':(C_,'the log is the same with the neighbouring member'),'159':(C_,'the log is the same with the neighbouring member')},
'00863ca0':{'33':(C_,'the last bit of the 1.0 is lost in the numbers of the log'),'10e':AT,'89':(C_,'the log is the same with the neighbouring member')},
'00896120':{'17':BIT,'3b':KIND},
'008bc1a0':{'113':(S_,'the way for a full vector gives the same list in new memory'),'11e':(D_,'the end of the list of places in a register is used on'),'13':(C_,'the last bit of the 3.0 is lost in the text of the log'),'66':SIGN,'9a':SIGN,'251':(C_,'the log is the same with the neighbouring member')},
'008dd7e0':{'35':START,'158':BIT,'213':BIT,'237':KIND,'57':(C_,'the height of the place is not told by the log')},
}
NEV={('005d8978','b9'):'the arm for a text without memory; the stand-ins always give one',('005d8978','19a'):'the arm for a text without memory; the stand-ins always give one',('005f64dd','b9'):'the list is always filled up to a full row, so the level does not fall below 0',
('00607330','3f1'):'needs a fourth book in the hands of the hero',('00607330','3f6'):'needs a fourth book in the hands of the hero',('00607330','61e'):'the counted pointer holds nothing before',('00607330','c65'):'the counted pointer is the last owner',('00621a20','22d'):'filler that a jump passes over',('00863ca0','ba'):'filler that a jump passes over',('0063fd40','288'):'there is nothing behind the part that is taken out',('0077d5b0','4b3'):'the room is reserved before',('008bc1a0','126'):'the room is reserved before'}
G={(q[0],q[1][1:].split()[0]):q[2] for q in (l.rstrip('\n').split('\t') for l in open('garb.tsv'))}
out=['row\tplace\tinstruction\twhat it means\twhy no test notices it'];bad=[]
for r,at,say,k,full,re_ in J:
    if re_=='never':
        t=NEV.get((r,at)) or ('the arm for an object that was not made or for a call of new without memory; it writes the null pointer' if say.startswith('store') and (k in('ANEW','READ','DEAD')) else None)
        q=(N_,t)
    elif r in R and at in R[r]:q=R[r][at]
    elif k=='DEAD':q=(D_,'the stack word is not read again before it gets a new value')
    elif k=='ANEW':q=(D_,'a call that gets the address of the word writes it before it is read')
    elif k=='FLAG':q=(S_,'the flag word of temporaries: the bit is set again before it is asked, or is not set in the pattern of the stack')
    elif k=='ENDOFMAP':q=(S_,'the end of the component map, read only to see that the entry found is not the end; the wrong word is not that entry either')
    elif k=='NULLDEF':q=(S_,'the argument that marks the constructor for the null pointer; it does not read it')
    elif k=='KINDBIT':q=BIT
    else:q=(None,None)
    if say.startswith('store') and re_!='never' and q[0]!=C_:                                           # measured: another value in the same place (garb.tsv)
        g=G[r,at]
        if g=='read':q=(S_,'the place holds this value already; any other value is noticed')
        elif g=='not read' and q[0]!=D_:q=(D_,{'FLAG':'the flag word of temporaries: its bits are set again before they are asked, and any other value there goes unnoticed too'}.get(k,'nothing reads it before the next write; any other value there goes unnoticed too'))
        elif g=='not read':q=(D_,q[1]+'; any other value there goes unnoticed too')
    if not q[1]:bad.append((r,at,say,k,re_));continue
    out.append('\t'.join((r,'+'+at,say,q[1],q[0])))
F={('005cacb9','1dd'):'the start value 0 of the second damage; no case shows it without a second weapon',('00659800','239'):'the log is the same with the old value',('00659800','31d'):'the height of the place is not told by the log',('00659800','392'):'the log is the same with the old value',('00659800','3c6'):'the height of the place is not told by the log',('0078809b','ae'):'the log does not show this number of the start record',('0078809b','b5'):'the log does not show this number of the start record'}
for l in open('ctlf.log'):
    m=re.match(r'(\w{8}) float.*not noticed: (\[.*)',l)
    for p in eval(m[2]) if m else ():
        at,say=p[1:].split(' ',1);out.append('\t'.join((m[1],'+'+at,say,F[m[1],at],C_)))
open('SCRATCH/lanes/CB3/in/C_NCURE_6/logs/tests_unnoticed.tsv','w').write('\n'.join(out)+'\n')
import collections
print(len(out)-1,collections.Counter(l.split('\t')[4] for l in out[1:]));print('NO REASON',bad)
used={(r,a) for r,a,*_ in J};print('unused',[(r,a) for r in R for a in R[r] if (r,a) not in used])
