/// @file

#include "ivory.h"
#include "memo_sites.h"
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

//  A formula made to share a memo site's mug, so that the flag takes it for
//  a site: [11 x b]. x is a static hint that vere ignores, found by
//  inverting the mug. b prints "x", then asks the scry gate in scope for
//  [0 subject]:
//
//    [11 [%slog 1 0 %leaf "x"] 12 [1 0] 0 1]
//
#define FOL_C  "[11 3.595.541.265 11 "                                  \
               "[1.735.355.507 1 0 1.717.658.988 120 0] 12 [1 0] 0 1]"

//  f is that formula. one, two and five are scry gates that answer 111, 222
//  and 5. via is a scry gate that runs f itself and answers [100 product].
//
#define PRE_C  "=/(f " FOL_C " "                                        \
               "=/(one |=(^ `(unit (unit))`[~ ~ 111]) "                 \
               "=/(two |=(^ `(unit (unit))`[~ ~ 222]) "                 \
               "=/(five |=(^ `(unit (unit))`[~ ~ 5]) "                  \
               "=/(via |=(^ `(unit (unit))`[~ ~ 100 .*(7 f)]) "
#define END_C  ")))))"

static const struct {
  const c3_c* txt_c;  //  hoon
  const c3_c* pro_c;  //  its product, as hoon
  c3_w        off_w;  //  times b runs without the flag
  c3_w        yes_w;  //  and with it
} sky_u[] = {
  //  twice on one road: the second is a hit
  //
  { PRE_C "(mink [. !=([.*(7 f) .*(7 f)])] one)" END_C,
    "[0 111 111]", 2, 1 },
  //  a road under another gate between two runs: it does not see the outer
  //  road's product, and leaves none of its own
  //
  { PRE_C "(mink [. !=([.*(7 f) (mink [7 f] two) .*(7 f)])] one)" END_C,
    "[0 111 [0 222] 111]", 3, 2 },
  //  the inner road first
  //
  { PRE_C "(mink [. !=([(mink [7 f] two) .*(7 f)])] one)" END_C,
    "[0 [0 222] 111]", 2, 2 },
  //  the scry gate runs the formula too, on a road of its own
  //
  { PRE_C "(mink [. !=([.*(7 f) (mink [. !=([.*(7 f) .*(7 f)])] via) "
          ".*(7 f)])] five)" END_C,
    "[0 5 [0 [100 5] [100 5]] 5]", 6, 3 },
};

#define SKY_LEN  (sizeof(sky_u) / sizeof(sky_u[0]))

static c3_w    use_w;  //  entries in the transient cache as the last wish ended
static c3_w    max_w;  //  and that cache's limit
static u3_noun say;    //  what b prints
static c3_w    say_w;  //  and how often it has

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

/* _soft(): the product of hoon [txt_c], off the home road as an event runs.
*/
static u3_noun
_soft(const c3_c* txt_c)
{
  u3_noun gon = u3m_soft(0, _wish, u3i_string(txt_c));
  u3_noun pro;

  if ( 0 != u3h(gon) ) {
    printf("*** fail wish: %s\n", txt_c);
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
    off[i_w]   = _soft(wis_c[i_w]);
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
    u3_noun pro = _soft(wis_c[i_w]);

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
    u3_noun pro = _soft(wis_c[i_w]);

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

/* _slog(): count the slogs that are what b prints.
*/
static void
_slog(u3_noun hod)
{
  if ( c3y == u3r_sing(hod, say) ) {
    say_w++;
  }
  u3z(hod);
}

/* _test_scry(): a site's product under one scry gate is not reused under
**               another. A scry gate is in scope for the life of a road,
**               and the memo of a site, like that of `~+`, belongs to one
**               road.
*/
static void
_test_scry(void)
{
  u3_noun fol = _soft(FOL_C);
  c3_w    i_w;

  if ( u3r_mug(fol) != u3n_memo_sites[0] ) {
    printf("*** fail the scry formula's mug %u is no site's\n", u3r_mug(fol));
    exit(1);
  }
  u3z(fol);

  say        = u3nt(0, c3__leaf, u3nc('x', u3_nul));
  u3C.slog_f = _slog;

  for ( i_w = 0; i_w < SKY_LEN; i_w++ ) {
    u3_noun wan = _soft(sky_u[i_w].pro_c);
    c3_w    set_w;

    for ( set_w = 0; set_w < 2; set_w++ ) {
      c3_w    wan_w = set_w ? sky_u[i_w].yes_w : sky_u[i_w].off_w;
      u3_noun pro;

      _flag(__(set_w));
      say_w = 0;
      pro   = _soft(sky_u[i_w].txt_c);

      if ( c3n == u3r_sing(pro, wan) ) {
        printf("*** fail scry %u, flag %u: not %s\n",
               i_w, set_w, sky_u[i_w].pro_c);
        exit(1);
      }
      if ( say_w != wan_w ) {
        printf("*** fail scry %u, flag %u: the body ran %u times, not %u\n",
               i_w, set_w, say_w, wan_w);
        exit(1);
      }
      u3z(pro);
    }
    u3z(wan);
  }

  _flag(c3n);
  u3C.slog_f = 0;
  u3z(say);
}

/* main(): run all test cases.
*/
int
main(int argc, char* argv[])
{
  _setup();

  _test_memo_sites();
  _test_scry();

  //  GC
  //
  u3m_grab(u3_none);

  fprintf(stderr, "test memo sites: ok\n");
  return 0;
}
