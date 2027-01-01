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
    Precision of the inputs
    https://gitlab.inria.fr/mpfr/mpfr/-/blob/4.2.1/doc/mpfr.texi#L971-972

    The references are computed by the same function from the same values with `REF_PREC`,
    and are validated by MPFR before they are used.
*/

/* This must not be lower than any precision in `TEST_PREC_LIST`, because the operands and the results have those precisions */
static const mpfr_prec_t REF_PREC = 500;

/* The operands are INPUT / INPUT_DIVISOR, so that they use all bits of their precisions */
static const long INPUT_DIVISOR = 7;
static const long INPUT_MIN     = 1;
static const long INPUT_MAX     = 5;



static int printf_res(mpfi_srcptr ref, mpfi_srcptr res, mpfi_srcptr x, mpfi_srcptr y)
{
    printf("\n");

    printf("prec x %ld, y %ld, res %ld\n", (long) mpfi_get_prec(x), (long) mpfi_get_prec(y), (long) mpfi_get_prec(res));

    printf_interval( "x  ", x   );
    printf_interval( "y  ", y   );
    printf_interval( "res", res );
    printf_interval( "ref", ref );

    printf("\n");

    return EXIT_SUCCESS;
}



static bool is_same_interval(mpfi_srcptr x, mpfi_srcptr y)
{
    return mpfr_equal_p( &( x->left  ), &( y->left  ) )
        && mpfr_equal_p( &( x->right ), &( y->right ) );
}



static void validate_ref_prec(void)
{
    for (int i = 0; i < TEST_PREC_LIST_LEN; i++)
    {
        assert( REF_PREC >= TEST_PREC_LIST[i] );
    }
}



static void validate_agm(mpfi_srcptr ref, mpfi_srcptr x, mpfi_srcptr y)
{
    mpfi_t tight;

    mpfi_init2(tight, REF_PREC);

    mpfr_agm( &( tight->left  ), &( x->left  ), &( y->left  ), MPFR_RNDD );
    mpfr_agm( &( tight->right ), &( x->right ), &( y->right ), MPFR_RNDU );

    assert( mpfi_is_inside(tight, ref) || printf_res(tight, ref, x, y) );

    mpfi_clear(tight);
}



static void test_agm(mpfi_srcptr x, mpfi_srcptr y, mpfi_srcptr x_ref, mpfi_srcptr y_ref, const mpfr_prec_t prec)
{
    mpfi_t ref, res;

    mpfi_init2( ref , prec );
    mpfi_init2( res , prec );



    const int inexact_ref = mpfi_agm(ref, x_ref, y_ref);

    validate_agm(ref, x_ref, y_ref);

    const int inexact = mpfi_agm(res, x, y);

    assert( ( is_same_interval(res, ref) && inexact == inexact_ref ) || printf_res(ref, res, x, y) );



    mpfi_clear( ref );
    mpfi_clear( res );
}



static void test_per_prec(const mpfr_prec_t prec_x, const mpfr_prec_t prec_y)
{
    mpfi_t x, y, x_ref, y_ref;

    mpfi_init2( x     , prec_x   );
    mpfi_init2( y     , prec_y   );
    mpfi_init2( x_ref , REF_PREC );
    mpfi_init2( y_ref , REF_PREC );



    for (long i = INPUT_MIN; i <= INPUT_MAX; i++)
    for (long j = INPUT_MIN; j <= INPUT_MAX; j++)
    {
        mpfi_set_si( x, i );
        mpfi_set_si( y, j );

        mpfi_div_si( x, x, INPUT_DIVISOR );
        mpfi_div_si( y, y, INPUT_DIVISOR );

        mpfi_set( x_ref, x );
        mpfi_set( y_ref, y );

        for (int k = 0; k < TEST_PREC_LIST_LEN; k++)
        {
            test_agm(x, y, x_ref, y_ref, TEST_PREC_LIST[k]);
        }
    }



    mpfi_clear( x     );
    mpfi_clear( y     );
    mpfi_clear( x_ref );
    mpfi_clear( y_ref );
}



int main(void)
{
    validate_ref_prec();

    for (int i = 0; i < TEST_PREC_LIST_LEN; i++)
    for (int j = 0; j < TEST_PREC_LIST_LEN; j++)
    {
        test_per_prec(TEST_PREC_LIST[i], TEST_PREC_LIST[j]);
    }

    return EXIT_SUCCESS;
}
