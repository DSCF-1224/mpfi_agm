#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <mpfr.h>
#include <mpfi.h>
#include "../src/mpfi_agm.h"
#include "mpfi_agm_test_prec.h"
#include "printf_interval.h"



static const long INPUT_MAX = 5;



static int printf_res(mpfi_srcptr res, mpfi_srcptr x, mpfi_srcptr y, const int inexact)
{
    printf("\n");

    printf_interval( "x  ", x   );
    printf_interval( "y  ", y   );
    printf_interval( "agm", res );

    printf("return value : %d\n", inexact);

    return EXIT_SUCCESS;
}



/* `INPUT_MAX + 1` stands for the infinity */
static void set_endpoint(mpfr_ptr res, const long src)
{
    if (src > INPUT_MAX)
    {
        mpfr_set_inf(res, 1);
    }
    else
    {
        mpfr_set_si(res, src, MPFR_RNDN);
    }
}



/* mpfr_agm returns zero if and only if its result is exact */
static void test_return_value_unit(mpfi_ptr res, mpfi_srcptr x, mpfi_srcptr y)
{
    mpfr_t ref;

    const int inexact = mpfi_agm(res, x, y);

    if ( mpfi_nan_p(res) )
    {
        assert( MPFI_BOTH_ARE_EXACT(inexact) || printf_res(res, x, y, inexact) ); return;
    }

    mpfr_init2( ref, mpfi_get_prec(res) );

    const bool is_left_inexact  = mpfr_agm( ref, &( x->left  ), &( y->left  ), MPFR_RNDD ) != 0;
    const bool is_right_inexact = mpfr_agm( ref, &( x->right ), &( y->right ), MPFR_RNDU ) != 0;

    assert( ( ( MPFI_LEFT_IS_INEXACT  (inexact) != 0 ) == is_left_inexact  ) || printf_res(res, x, y, inexact) );
    assert( ( ( MPFI_RIGHT_IS_INEXACT (inexact) != 0 ) == is_right_inexact ) || printf_res(res, x, y, inexact) );

    mpfr_clear(ref);
}



static void test_return_value_per_prec(const mpfr_prec_t prec)
{
    mpfi_t res, x, y;

    mpfi_init2( res , prec );
    mpfi_init2( x   , TEST_PREC_LIST[0] );
    mpfi_init2( y   , TEST_PREC_LIST[0] );

    for (long x_l = 0  ; x_l <= INPUT_MAX + 1; x_l++)
    for (long x_r = x_l; x_r <= INPUT_MAX + 1; x_r++)
    for (long y_l = 0  ; y_l <= INPUT_MAX + 1; y_l++)
    for (long y_r = y_l; y_r <= INPUT_MAX + 1; y_r++)
    {
        set_endpoint( &( x->left  ), x_l );
        set_endpoint( &( x->right ), x_r );
        set_endpoint( &( y->left  ), y_l );
        set_endpoint( &( y->right ), y_r );

        test_return_value_unit(res, x, y);
    }

    mpfi_clear( res );
    mpfi_clear( x   );
    mpfi_clear( y   );
}



/* The result can be exact even if the operations to compute it were rounded */
static void test_exact_after_rounding_per_prec(const mpfr_prec_t prec)
{
    mpfi_t res, res_a, res_g, x;

    mpfi_init2( res   , prec );
    mpfi_init2( res_a , prec );
    mpfi_init2( res_g , prec );
    mpfi_init2( x     , prec );

    /*
        1/3 is used because the product is rounded for every precision.
        It is 0.010101... in binary, so that its last bit is 1 after rounding to `prec` bits.
        The square of such a number needs at least `2 * prec - 1` bits.
        The squares of small integers are exact unless the precision is low.
    */

    mpfr_set_ui ( &( x->left  ), 1UL                , MPFR_RNDN );
    mpfr_div_ui ( &( x->left  ), &( x->left  ), 3UL , MPFR_RNDN );
    mpfr_set    ( &( x->right ), &( x->left  )      , MPFR_RNDN );



    /* The geometric mean of the same points is not exact, because the product was rounded */

    mpfi_agm_step(res_a, res_g, x, x);

    assert( !mpfr_equal_p( &( res_g->left ), &( res_g->right ) ) );



    const int inexact = mpfi_agm(res, x, x);

    assert( MPFI_BOTH_ARE_EXACT(inexact) || printf_res(res, x, x, inexact) );

    assert( mpfr_equal_p( &( res->left  ), &( x->left  ) ) || printf_res(res, x, x, inexact) );
    assert( mpfr_equal_p( &( res->right ), &( x->right ) ) || printf_res(res, x, x, inexact) );



    mpfi_clear( res   );
    mpfi_clear( res_a );
    mpfi_clear( res_g );
    mpfi_clear( x     );
}



int main(void)
{
    for (int i = 0; i < TEST_PREC_LIST_LEN; i++)
    {
        test_return_value_per_prec         ( TEST_PREC_LIST[i] );
        test_exact_after_rounding_per_prec ( TEST_PREC_LIST[i] );
    }

    for (int i = 0; i < TEST_LOW_PREC_LIST_LEN; i++)
    {
        test_return_value_per_prec         ( TEST_LOW_PREC_LIST[i] );
        test_exact_after_rounding_per_prec ( TEST_LOW_PREC_LIST[i] );
    }

    return EXIT_SUCCESS;
}
