/// @file

#include "ivory.h"
#include "noun.h"
#include "ur/ur.h"
#include "vere.h"

//  hoon for the ivory pill's parser and compiler to work on
//
static const c3_c* wis_c[] = {
  "(add 2 2)",
  "(roll (turn (gulf 1 20) |=(a=@ (mul a a))) add)",
  "=+(a=|=(n=@ ?:((lth n 2) n (add $(n (dec n)) $(n (dec (dec n)))))) (a 15))",
  "(scot %ud 1.234.567)",
  "^-((list @ud) (flop (gulf 1 5)))",
  "(~(got by (malt ~[[1 2] [3 4]])) 3)",
  "=/(a=(unit [@ ?]) `[5 &] ?~(a 0 ?:(+.u.a -.u.a 1)))",
};

#define WIS_LEN  (sizeof(wis_c) / sizeof(wis_c[0]))

static c3_w use_w;  //  entries in the transient cache as the last wish ended
static c3_w max_w;  //  and that cache's limit

/* _setup(): prepare for tests.
*/
static void
_setup(void)
{
  c3_d          len_d = u3_Ivory_pill_len;
  c3_y*         byt_y = u3_Ivory_pill;
  u3_cue_xeno*  sil_u;
  u3_weak       pil;

  u3C.wag_w |= u3o_hashless;
  u3C.hap_w  = 50000;  //  as main() sets it
  u3m_boot_lite(1 << 28);
  sil_u = u3s_cue_xeno_init_with(ur_fib27, ur_fib28);
  if ( u3_none == (pil = u3s_cue_xeno_with(sil_u, len_d, byt_y)) ) {
    printf("*** fail _setup 1\n");
    exit(1);
  }
  u3s_cue_xeno_done(sil_u);
  if ( c3n == u3v_boot_lite(pil) ) {
    printf("*** fail _setup 2\n");
    exit(1);
  }
}

/* _wish(): the product of hoon [txt]; note the road's transient cache.
*/
static u3_noun
_wish(u3_noun txt)
{
  u3_noun   pro   = u3v_wish_n(txt);
  u3h_root* har_u = u3to(u3h_root, u3R->cax.har_p);

  use_w = har_u->use_w;
  max_w = har_u->max_w;
  return pro;
}

/* _soft(): the product of wish [i_w], off the home road as an event runs.
*/
static u3_noun
_soft(c3_w i_w)
{
  u3_noun gon = u3m_soft(0, _wish, u3i_string(wis_c[i_w]));
  u3_noun pro;

  if ( 0 != u3h(gon) ) {
    printf("*** fail wish %u: %s\n", i_w, wis_c[i_w]);
    exit(1);
  }
  pro = u3k(u3t(gon));
  u3z(gon);
  return pro;
}

/* _flag(): set or clear the flag, as a process started that way has it:
**          with no program compiled the other way.
*/
static void
_flag(c3_o set_o)
{
  if ( c3y == set_o ) {
    u3C.wag_w |= u3o_memo_sites;
  }
  else {
    u3C.wag_w &= ~u3o_memo_sites;
  }
  u3j_reclaim();
  u3n_reclaim();
}

/* _test_memo_sites(): with the flag every product is the same, the sites
**                     save into a larger cache, and without it again
**                     nothing of them is left.
*/
static void
_test_memo_sites(void)
{
  u3_noun off[WIS_LEN];
  c3_w    off_w[WIS_LEN];
  c3_w    i_w;

  for ( i_w = 0; i_w < WIS_LEN; i_w++ ) {
    off[i_w]   = _soft(i_w);
    off_w[i_w] = use_w;

    if ( max_w != u3C.hap_w ) {
      printf("*** fail cache limit %u without the flag\n", max_w);
      exit(1);
    }
  }
  if ( c3n == u3r_sing(4, off[0]) ) {
    printf("*** fail (add 2 2)\n");
    exit(1);
  }

  _flag(c3y);

  for ( i_w = 0; i_w < WIS_LEN; i_w++ ) {
    u3_noun pro = _soft(i_w);

    if ( c3n == u3r_sing(pro, off[i_w]) ) {
      printf("*** fail wish %u differs with the flag: %s\n", i_w, wis_c[i_w]);
      exit(1);
    }
    if ( use_w <= off_w[i_w] ) {
      printf("*** fail wish %u saved %u with the flag, %u without\n",
             i_w, use_w, off_w[i_w]);
      exit(1);
    }
    if ( max_w != (1U << 20) ) {
      printf("*** fail cache limit %u with the flag\n", max_w);
      exit(1);
    }
    u3z(pro);
  }

  _flag(c3n);

  for ( i_w = 0; i_w < WIS_LEN; i_w++ ) {
    u3_noun pro = _soft(i_w);

    if ( c3n == u3r_sing(pro, off[i_w]) ) {
      printf("*** fail wish %u differs after the flag: %s\n", i_w, wis_c[i_w]);
      exit(1);
    }
    if ( use_w != off_w[i_w] ) {
      printf("*** fail wish %u saved %u after the flag, %u before\n",
             i_w, use_w, off_w[i_w]);
      exit(1);
    }
    u3z(pro);
    u3z(off[i_w]);
  }
}

/* main(): run all test cases.
*/
int
main(int argc, char* argv[])
{
  _setup();

  _test_memo_sites();

  //  GC
  //
  u3m_grab(u3_none);

  fprintf(stderr, "test memo sites: ok\n");
  return 0;
}
