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



static int printf_res(mpfi_srcptr res, mpfi_srcptr x, mpfi_srcptr y)
{
    printf("\n");

    printf_interval( "x  ", x   );
    printf_interval( "y  ", y   );
    printf_interval( "res", res );

    return EXIT_SUCCESS;
}



/*
    A valid interval of MPFI has neither -0 as its left endpoint nor +0 as its right endpoint.
    https://gitlab.inria.fr/mpfi/mpfi/-/blob/1.5.4/mpfi/doc/mpfi.texi#L435-443
*/
static bool has_valid_zero(mpfi_srcptr x)
{
    const bool is_left_valid  = !mpfr_zero_p( &( x->left  ) ) || !mpfr_signbit( &( x->left  ) );
    const bool is_right_valid = !mpfr_zero_p( &( x->right ) ) ||  mpfr_signbit( &( x->right ) );

    return is_left_valid && is_right_valid;
}



static void test_signed_zero_unit(mpfi_ptr res, mpfi_ptr res_a, mpfi_ptr res_g, mpfi_srcptr x, mpfi_srcptr y)
{
    mpfi_agm_step(res_a, res_g, x, y);

    assert( has_valid_zero(res_a) || printf_res(res_a, x, y) );
    assert( has_valid_zero(res_g) || printf_res(res_g, x, y) );

    mpfi_agm(res, x, y);

    assert( has_valid_zero(res) || printf_res(res, x, y) );
}



/* Every operand has 0 as its left endpoint. Both signs of zeros are tested, including those of invalid intervals. */
static void test_signed_zero_per_prec(const mpfr_prec_t prec)
{
    mpfi_t res, res_a, res_g, x, y;

    mpfi_init2( res   , prec );
    mpfi_init2( res_a , prec );
    mpfi_init2( res_g , prec );
    mpfi_init2( x     , prec );
    mpfi_init2( y     , prec );

    for (int  sign_x = -1; sign_x <= 1        ; sign_x += 2)
    for (int  sign_y = -1; sign_y <= 1        ; sign_y += 2)
    for (long x_r    =  0; x_r    <= INPUT_MAX; x_r++      )
    for (long y_r    =  0; y_r    <= INPUT_MAX; y_r++      )
    {
        mpfr_set_zero ( &( x->left ), sign_x );
        mpfr_set_zero ( &( y->left ), sign_y );

        mpfr_set_si ( &( x->right ), x_r, MPFR_RNDU );
        mpfr_set_si ( &( y->right ), y_r, MPFR_RNDU );

        /* -0 is the valid right endpoint */

        if (x_r == 0) mpfr_set_zero( &( x->right ), -1 );
        if (y_r == 0) mpfr_set_zero( &( y->right ), -1 );

        test_signed_zero_unit(res, res_a, res_g, x, y);
    }

    mpfi_clear( res   );
    mpfi_clear( res_a );
    mpfi_clear( res_g );
    mpfi_clear( x     );
    mpfi_clear( y     );
}



int main(void)
{
    for (int i = 0; i < TEST_PREC_LIST_LEN; i++)
    {
        test_signed_zero_per_prec( TEST_PREC_LIST[i] );
    }

    for (int i = 0; i < TEST_LOW_PREC_LIST_LEN; i++)
    {
        test_signed_zero_per_prec( TEST_LOW_PREC_LIST[i] );
    }

    return EXIT_SUCCESS;
}
