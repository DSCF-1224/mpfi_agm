#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <mpfr.h>
#include <mpfi.h>
#include "../src/mpfi_agm.h"
#include "mpfi_agm_test_prec.h"
#include "printf_interval.h"



/* The references are computed by `mpfi_agm` itself, and are validated against `mpfr_agm` in `check_point_input` */

static const long INPUT_MIN = 1;
static const long INPUT_MAX = 5;



static int printf_res(mpfi_srcptr ref, mpfi_srcptr res, mpfi_srcptr x, mpfi_srcptr y)
{
    printf("\n");

    printf_interval( "x  ", x   );
    printf_interval( "y  ", y   );
    printf_interval( "agm", res );
    printf_interval( "ref", ref );

    printf("\n");

    return EXIT_SUCCESS;
}



/* Each endpoint of the result must be as tight as the result for the corresponding point inputs */

static void test_tightness_unit(mpfi_srcptr x, mpfi_srcptr y, const mpfr_prec_t prec)
{
    mpfi_t ref, res, point_x, point_y;

    mpfi_init2( ref     , prec );
    mpfi_init2( res     , prec );
    mpfi_init2( point_x , prec );
    mpfi_init2( point_y , prec );



    mpfi_agm(res, x, y);



    mpfi_set_fr( point_x, &( x->left ) );
    mpfi_set_fr( point_y, &( y->left ) );

    mpfi_agm(ref, point_x, point_y);

    assert( mpfi_is_inside_fr( &( res->left ), ref ) || printf_res(ref, res, x, y) );



    mpfi_set_fr( point_x, &( x->right ) );
    mpfi_set_fr( point_y, &( y->right ) );

    mpfi_agm(ref, point_x, point_y);

    assert( mpfi_is_inside_fr( &( res->right ), ref ) || printf_res(ref, res, x, y) );



    mpfi_clear( ref     );
    mpfi_clear( res     );
    mpfi_clear( point_x );
    mpfi_clear( point_y );
}



static void test_tightness_per_prec(const mpfr_prec_t prec)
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

        test_tightness_unit(x, y, prec);
    }



    mpfi_clear( x );
    mpfi_clear( y );
}



int main(void)
{
    for (int i = 0; i < TEST_PREC_LIST_LEN; i++)
    {
        test_tightness_per_prec(TEST_PREC_LIST[i]);
    }

    return EXIT_SUCCESS;
}
