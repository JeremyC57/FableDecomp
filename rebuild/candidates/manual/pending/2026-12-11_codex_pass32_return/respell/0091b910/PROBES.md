# std::_List_base<CTCPerceiveThing*>::~_List_base

FableWin 02BD3961 destroys list<CTCPerceiveThing*> at the end of the block. Retail 0091B9B0 is the separate five-byte derived list destructor jumping to this full _List_base destructor. Update inlines the derived forwarder and calls the base directly at 0091B6C0. The old GUI SortTreeRecursively name used a synthetic TreeList.
