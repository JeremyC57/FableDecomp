# TITLE: what the function does (unit and thin row). SHAPE: what of the spelling Fable.exe's bytes need (unit only).
TITLE={
'005a04f7':'builds the trade list of a normal shop for the pad: below each of the SELL, BUY and WANTED entries a description, a title and one sub list per menu branch with the items in it; the counts stand behind the captions of the branches, of clothing, weapons and items, and of the entry. Then the hero\'s gold and the screen title, which is the name of the shop when the text bank has it',
'005a94bd':'opens the trade screen for the pad: fades three sound groups out, stops the drawing of the 3D scene, collects what the hero can sell and what the shop sells, drops what this kind of shop does not deal in, and builds the list of a barber, a tattooist, a vendor of titles or a normal shop',
'0059c6b0':'adds `count` items of a type to the category of the current trade type; false when there is no such category',
'005a30a1':'fills `result` with what the shop sells. Cards and titles that the hero owns and that this kind of shop deals in count as in stock and go into SpecialItemsToDelete; a normal item that is sold out goes to NotInStock',
'0059c6dd':'adds a thing to the category of the current trade type, with the selected flag and the price; true on success. add_quick_access and silent are not used',
'0059c710':'adds `count` items of a type to the category of the current trade type, with the selected flag and the price; true on success. add_quick_access and silent are not used',
'0059c747':'removes `count` items of a type from the category of the current trade type, if there is one',
'0059b6f4':'the category index that belongs to CategoryIdent in the table of two (0x0137CCDC), else -1',
'0059d9ad':'empties both trade categories, first the sell category, then the buy category',
'005a3436':'sells the highlighted item: the shop buys it at its current buy price, the hero is paid, the item leaves the inventory. Then the trade lists are built again, also when nothing was highlighted',
'005a3581':'buys the highlighted item when the hero can pay for it and has room for it, then builds the trade lists again',
'005aecc0':'sells `count` of the item behind an entry of the sell list (pad): the entry, its branch and the totals go down, the shop buys, the hero is paid, entries that the hero can pay for now can be chosen again, and the item joins the buy side',
'005af64e':'buys `count` of the item behind an entry of the buy list (pad): a tattoo or hair card is applied, a title is given to the hero, anything else goes into the inventory and, if it can be sold again, joins the sell side. The stock of a normal item goes down, a special item never runs out',
'0059b79a':'the branch of the trade menu (pad) that an item belongs to by its inventory category, and in `type` whether that is clothing, weapons or items',
'005a3734':'counts again what the hero can buy (pad), that is what he can pay for and has room for, or a special item that he does not own: for each branch, for clothing, weapons, items and special items; writes the numbers behind the captions',
'005ae972':'builds the buy screen for the mouse again: of a normal shop when the top list is PC_TOP_LEVEL_TRADE_LIST, else of a shop for special items',
'005ac0ee':'builds the sell screen for the mouse again',
'005ac0fe':'builds the screen of the wanted items for the mouse again',
'005ac10e':'builds the buy screen for the mouse: one sub list per menu branch with what the shop sells and what is sold out, the counts behind the captions, the descriptions and subtitles, and the hero\'s gold',
'005a4cdd':'builds the sell screen for the mouse: what the hero can sell (nothing at a barber, tattooist or vendor of titles) without hair and tattoo cards, one sub list per menu branch, the counts, descriptions, subtitles and the hero\'s gold. It also fills ItemsToBuy with the stock of the shop, by a running index',
'005a5b31':'builds the screen of the items that the shop wants, for the mouse: one sub list per menu branch, the counts, descriptions, subtitles and the hero\'s gold',
'005aceda':'opens the trade screen for the mouse: fades three sound groups out, collects what the hero can sell and what the shop sells, drops what this kind of shop does not deal in, and builds the top list',
'005a6769':'builds the top list of a normal shop for the mouse: the entries SELL, BUY and WANTED with their counts',
}
SHAPE={
'005a04f7':"""The text of the one-off subtitle is one variable in the BUY and WANTED parts, which their loops over the entries use again; the SELL
part has its own. The three-term sums behind the captions are ordered by VC7.1 after the number of temporaries before them: BUY names its
subtitle through the counted pointer, SELL and WANTED through the CText pointer.""",
'0059c6b0':"""This function and the next three keep `this` in edx across the call of GetCategoryIndexForTradeType: VC7.1 knows from the body in
this file that it changes only eax and ecx.""",
'005a30a1':"""The order of the else-if chain and the one store in each arm are Fable.exe's: each store has its own call of operator[].""",
'0059b79a':"""Every arm asks for its own branch and then stores the type. The name is built straight in the argument's place, because CCharString
declares its copy constructor. The twelve look-ups are all done; four of their numbers are not used. Callers know from this body that it
only writes `type`.""",
'005a3734':"""The stock test is a named bool that is read twice; `continue` folds it into one jump. The loop that sets the numbers of the branches to 0
keeps end() in a variable.""",
'005ae972':"""The result of the comparison is a named bool, so the name ends before the branch.""",
'005af64e':"""The two card definitions come first, then the copy of the definition's number, the shop and the hero's numbers, the definition of the
item and, only when it is needed, its title. The three arms for clothing, weapons and items are written out; VC7.1 joins their ends. The
record of the item in ItemsToSell is searched by a loop with a flag and a break. The sub list of the branch is declared in the `if`.""",
'005a4cdd':"""VC7.1 knows from the body of InitialiseBuyableItems that nobody keeps the address of the vector; with a mere declaration the loop that
fills ItemsToBuy tests its end twice. The branch is copied into a variable for operator[], and the pair is made by std::make_pair.""",
'005a5b31':"""The comparison of a name with a literal is expanded in place up to the call of CBasicString<char>::operator== 0x004115A0. The first search
for the WANTED entry, whose result is not used, stands in Fable.exe as well (0x005A5BD2).""",
}
