/// @file
///
/// Memo sites: arms and gates of hoon.hoon, most of them in its parser and
/// its compiler, whose every run is memoized when u3o_memo_sites is set.
///
/// A site is a formula, known here by its mug as it stands in the ivory
/// pill of vere 4.6. Under another hoon.hoon the formulas differ, no mug
/// matches, and the flag does nothing. The comment on each mug names the
/// formula: an arm by its %fast name (nest/ut), an arm without one by its
/// core and axis (ut:22), and a gate or trap with no name by the arm it
/// most often runs in (~ in turn). Sorted by mug.

#ifndef U3_MEMO_SITES_H
#define U3_MEMO_SITES_H

#include "c3/c3.h"

static const c3_w u3n_memo_sites[] = {
  17325975U,    //  two:6102
  47085115U,    //  ut:22
  178266687U,   //  qua:1396660
  242158429U,   //  ~ in fun/comp
  370061608U,   //  ~ in fun/comp
  462134218U,   //  two:6103
  542524636U,   //  ~ in mull/ut
  558508389U,   //  ~ in pose
  561303607U,   //  nest/ut
  619338726U,   //  ~ in fun/comp
  672008821U,   //  ~ in fun/comp
  750052619U,   //  qua:5586679
  760549454U,   //  ~ in fun/comp
  784483564U,   //  ap:10
  875589543U,   //  ~ in fun/comp
  889419589U,   //  qua:2726
  918256541U,   //  qua:87279
  1090807911U,  //  ~ in toss/ut
  1203430545U,  //  ~ in mint/ut
  1297082379U,  //  ~ in fun/comp
  1299992470U,  //  ~ in fun/comp
  1376179660U,  //  ~ in fork
  1423521016U,  //  so:4
  1426532871U,  //  ~ in redo/ut
  1491471421U,  //  ~ in turn
  1539823883U,  //  ~ in fun/comp
  1586853223U,  //  pen:6100
  1636405537U,  //  ~ in pose
  1730869849U,  //  ~ in so:4
  1874445987U,  //  qua:174591
  2005238272U,  //  ~ in fun/comp
  2021188969U,  //  ~ in fun/comp
  2109893797U,  //  ~ in pose
  2116094326U,  //  ~ in so:12125
};

#endif /* ifndef U3_MEMO_SITES_H */
