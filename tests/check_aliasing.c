#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <mpfr.h>
#include <mpfi.h>
#include "../src/mpfi_agm.h"
#include "mpfi_agm_test_prec.h"
#include "printf_interval.h"



/*
    The same variable can be used for the results and the operands.
    The references are computed by the same functions with different variables,
    and are validated in `check_interval_input`, `check_return_value`, `check_signed_zero` and `check_step`.
*/

static const long INPUT_MIN = 0;
static const long INPUT_MAX = 5;



static int printf_res(mpfi_srcptr ref, mpfi_srcptr res, mpfi_srcptr x, mpfi_srcptr y)
{
    printf("\n");

    printf_interval( "x  ", x   );
    printf_interval( "y  ", y   );
    printf_interval( "res", res );
    printf_interval( "ref", ref );

    printf("\n");

    return EXIT_SUCCESS;
}



static bool is_same_endpoint(mpfr_srcptr x, mpfr_srcptr y)
{
    /* `mpfr_equal_p` does not distinguish -0 from +0 */

    return mpfr_equal_p(x, y) && ( !mpfr_signbit(x) == !mpfr_signbit(y) );
}



static bool is_same_interval(mpfi_srcptr x, mpfi_srcptr y)
{
    return is_same_endpoint( &( x->left  ), &( y->left  ) )
        && is_same_endpoint( &( x->right ), &( y->right ) );
}



static void test_agm(mpfi_srcptr x, mpfi_srcptr y, const mpfr_prec_t prec)
{
    int inexact, inexact_ref;

    mpfi_t ref, res;

    mpfi_init2( ref , prec );
    mpfi_init2( res , prec );



    inexact_ref = mpfi_agm(ref, x, y);

    mpfi_set(res, x);

    inexact = mpfi_agm(res, res, y);

    assert( ( is_same_interval(res, ref) && inexact == inexact_ref ) || printf_res(ref, res, x, y) );

    mpfi_set(res, y);

    inexact = mpfi_agm(res, x, res);

    assert( ( is_same_interval(res, ref) && inexact == inexact_ref ) || printf_res(ref, res, x, y) );



    inexact_ref = mpfi_agm(ref, x, x);

    mpfi_set(res, x);

    inexact = mpfi_agm(res, res, res);

    assert( ( is_same_interval(res, ref) && inexact == inexact_ref ) || printf_res(ref, res, x, x) );



    mpfi_clear( ref );
    mpfi_clear( res );
}



static void test_step(mpfi_srcptr x, mpfi_srcptr y, const mpfr_prec_t prec)
{
    mpfi_t ref_a, ref_g, u, v;

    mpfi_init2( ref_a , prec );
    mpfi_init2( ref_g , prec );
    mpfi_init2( u     , prec );
    mpfi_init2( v     , prec );



    mpfi_agm_step(ref_a, ref_g, x, y);

    mpfi_set(u, x);
    mpfi_set(v, y);

    mpfi_agm_step(u, v, u, v);

    assert( is_same_interval(u, ref_a) || printf_res(ref_a, u, x, y) );
    assert( is_same_interval(v, ref_g) || printf_res(ref_g, v, x, y) );

    mpfi_set(u, x);
    mpfi_set(v, y);

    mpfi_agm_step(v, u, u, v);

    assert( is_same_interval(v, ref_a) || printf_res(ref_a, v, x, y) );
    assert( is_same_interval(u, ref_g) || printf_res(ref_g, u, x, y) );



    mpfi_clear( ref_a );
    mpfi_clear( ref_g );
    mpfi_clear( u     );
    mpfi_clear( v     );
}



static void test_per_prec(const mpfr_prec_t prec)
{
    mpfi_t x, y;

    mpfi_init2( x , prec );
    mpfi_init2( y , prec );



    for (long x_l = INPUT_MIN ; x_l <= INPUT_MAX; x_l++)
    for (long x_r = x_l       ; x_r <= INPUT_MAX; x_r++)
    for (long y_l = INPUT_MIN ; y_l <= INPUT_MAX; y_l++)
    for (long y_r = y_l       ; y_r <= INPUT_MAX; y_r++)
    {
        mpfi_interv_si( x, x_l, x_r );
        mpfi_interv_si( y, y_l, y_r );

        test_agm(x, y, prec);
        test_step(x, y, prec);
    }



    mpfi_clear( x );
    mpfi_clear( y );
}



int main(void)
{
    for (int i = 0; i < TEST_PREC_LIST_LEN; i++)
    {
        test_per_prec(TEST_PREC_LIST[i]);
    }

    for (int i = 0; i < TEST_LOW_PREC_LIST_LEN; i++)
    {
        test_per_prec(TEST_LOW_PREC_LIST[i]);
    }

    return EXIT_SUCCESS;
}
