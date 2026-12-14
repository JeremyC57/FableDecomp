# First-person camera update

Ego_r 00861460 and FableWin 029D23A0 identify NCameraModes::CFirstPerson::Update in cm_first_person.obj. The PC implementation occupies 00873690 through 008738EA, inclusive. The PC code computes a first-person camera offset from pitch, yaw, the cylinder radius and the two input axes.

FableWin 029D25F9 calls GFSin and the following instruction stores the result as a 32-bit float. FableWin 029D2632 calls GFCos, again immediately storing its double result as a float at 029D2637. Both scalars then go to C3DVector::operator*(float). The source makes those two conversions explicit on the original outwards expression. Both converted arguments are needed. On the ordinary vector scaling implementation the version with neither or with one conversion hoists the Rotate receiver address and differs by 31 bytes. With both, the pitch push at 0087388F, new_perp.Y store at 00873890 and receiver address at 00873899 all appear in their original order.

The current verification uses the shared opt-in and this row’s OPERANDS.tsv. The old vertex buffer label has the wrong class, function and purpose.

192 camera updates. Both float argument conversions restore scheduling. All 603 bytes rebound.  See FIXTURE_OWNERS.tsv.

## Fixture review

Ego_r 00861460 and FableWin 029D23A0. Both float conversions restore scheduling. All 603 bytes rebound. Setup checks all four inline observers before the linked update. No shared strong fixture definitions remain in the current full-source catalog scan. See FIXTURE_OWNERS.tsv.
