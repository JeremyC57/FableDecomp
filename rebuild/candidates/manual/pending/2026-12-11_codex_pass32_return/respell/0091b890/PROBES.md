# std::for_each

FableWin 02BD394F calls std::for_each with the non-const begin/end of the local list<CTCPerceiveThing*> and mem_fun(&CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing). Retail 0091B6B7 calls the exact 60-byte STLport specialization with _List_iterator<T,_Nonconst_traits<T> >. Former CListIterator is a synthetic class in the old source, which calls it a const_iterator in its comment.
