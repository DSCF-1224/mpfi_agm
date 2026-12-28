#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <mpfr.h>
#include <mpfi.h>
#include "../src/mpfi_agm.h"
#include "mpfi_agm_test_prec.h"



static const long INPUT_MIN = -5;
static const long INPUT_MAX =  5;

/* The AGM is NaN or zero for smaller inputs, so that the relative width is meaningless */
static const long WIDTH_INPUT_MIN = 1;



void mpfr_mpfi_set_inf(mpfr_ptr mpfr_res, mpfi_ptr mpfi_res, const int sign)
{
    mpfr_set_inf(mpfr_res, sign);

    mpfi_set_fr(mpfi_res, mpfr_res);
}



void mpfr_mpfi_set_si(mpfr_ptr mpfr_res, mpfi_ptr mpfi_res, const long src, mpfr_rnd_t rnd)
{
    mpfr_set_si(mpfr_res, src, rnd);

    mpfi_set_fr(mpfi_res, mpfr_res);
}



void mpfr_mpfi_set_zero(mpfr_ptr mpfr_res, mpfi_ptr mpfi_res, const int sign)
{
    mpfr_set_zero(mpfr_res, sign);

    mpfi_set_fr(mpfi_res, mpfr_res);
}



int printf_res_mpfr_and_mpfi(mpfr_srcptr mpfr_x, mpfr_srcptr mpfr_y, mpfr_srcptr mpfr_res, mpfi_srcptr mpfi_x, mpfi_srcptr mpfi_y, mpfi_srcptr mpfi_res)
{
    printf("\n");

    mpfr_printf( "x          : %Rf [%Rf %Rf]\n", mpfr_x, &(mpfi_x-> left), &(mpfi_x-> right) );
    mpfr_printf( "y          : %Rf [%Rf %Rf]\n", mpfr_y, &(mpfi_y-> left), &(mpfi_y-> right) );

    printf("\n");

    mpfr_printf( "mpfi.right : %Re\n", &( mpfi_res -> right ) );
    mpfr_printf( "mpfr       : %Re\n",    mpfr_res            );
    mpfr_printf( "mpfi.left  : %Re\n", &( mpfi_res -> left  ) );

    printf("\n");

    return EXIT_SUCCESS;
}



void test_point_input_unit_half(mpfr_ptr mpfr_res, mpfr_srcptr mpfr_x, mpfr_srcptr mpfr_y, mpfi_ptr mpfi_res, mpfi_srcptr mpfi_x, mpfi_srcptr mpfi_y)
{
    mpfi_agm(mpfi_res, mpfi_x, mpfi_y);

    /* The exact AGM lies between both roundings, so that the result must contain both of them */

    for (int i = 0; i < 2; i++)
    {
        const mpfr_rnd_t rnd = (i == 0) ? MPFR_RNDD : MPFR_RNDU;

        mpfr_agm(mpfr_res, mpfr_x, mpfr_y, rnd);

        if ( mpfr_nan_p(mpfr_res) )
        {
            assert( mpfr_nan_p( &( mpfi_res->left  )) || printf_res_mpfr_and_mpfi(mpfr_x, mpfr_y, mpfr_res, mpfi_x, mpfi_y, mpfi_res) );
            assert( mpfr_nan_p( &( mpfi_res->right )) || printf_res_mpfr_and_mpfi(mpfr_x, mpfr_y, mpfr_res, mpfi_x, mpfi_y, mpfi_res) );
        }
        else
        {
            assert( mpfr_lessequal_p( &(mpfi_res->left), mpfr_res  ) || printf_res_mpfr_and_mpfi(mpfr_x, mpfr_y, mpfr_res, mpfi_x, mpfi_y, mpfi_res) );
            assert( mpfr_lessequal_p( mpfr_res, &(mpfi_res->right) ) || printf_res_mpfr_and_mpfi(mpfr_x, mpfr_y, mpfr_res, mpfi_x, mpfi_y, mpfi_res) );
            assert( mpfi_is_inside_fr(mpfr_res, mpfi_res)            || printf_res_mpfr_and_mpfi(mpfr_x, mpfr_y, mpfr_res, mpfi_x, mpfi_y, mpfi_res) );
        }
    }
}



void test_point_input_unit(mpfr_ptr mpfr_res, mpfr_srcptr mpfr_x, mpfr_srcptr mpfr_y, mpfi_ptr mpfi_res, mpfi_srcptr mpfi_x, mpfi_srcptr mpfi_y)
{
    test_point_input_unit_half(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);
    test_point_input_unit_half(mpfr_res, mpfr_y, mpfr_x, mpfi_res, mpfi_y, mpfi_x);
}



void test_point_input_per_prec(const mpfr_prec_t prec)
{
    mpfr_t mpfr_res, mpfr_x, mpfr_y;
    mpfi_t mpfi_res, mpfi_x, mpfi_y;



    mpfr_init2(mpfr_res , prec);
    mpfr_init2(mpfr_x   , prec);
    mpfr_init2(mpfr_y   , prec);

    mpfi_init2(mpfi_res , prec);
    mpfi_init2(mpfi_x   , prec);
    mpfi_init2(mpfi_y   , prec);



    for (long i = INPUT_MIN; i <= INPUT_MAX; i++)
    {
        mpfr_mpfi_set_si(mpfr_x, mpfi_x, i, MPFR_RNDN);



        for (long j = i; j <= INPUT_MAX; j++)
        {
            mpfr_mpfi_set_si(mpfr_y, mpfi_y, j, MPFR_RNDN);

            if (i == j)
            {
                test_point_input_unit_half(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);
            }
            else
            {
                test_point_input_unit(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);
            }
        }



        mpfr_mpfi_set_inf(mpfr_y, mpfi_y, 1);

        test_point_input_unit(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);
    }



    mpfr_mpfi_set_inf(mpfr_x, mpfi_x, 1);

    mpfr_mpfi_set_inf(mpfr_y, mpfi_y, 1);

    test_point_input_unit_half(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);



    mpfr_mpfi_set_inf(mpfr_x, mpfi_x, -1);

    mpfr_mpfi_set_inf(mpfr_y, mpfi_y, 1);

    test_point_input_unit(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);



    mpfr_mpfi_set_zero(mpfr_x, mpfi_x, 1);

    mpfr_mpfi_set_inf(mpfr_y, mpfi_y, 1);

    test_point_input_unit(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);



    mpfr_mpfi_set_zero(mpfr_x, mpfi_x, -1);

    mpfr_mpfi_set_inf(mpfr_y, mpfi_y, 1);

    test_point_input_unit(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);



    mpfr_mpfi_set_zero(mpfr_x, mpfi_x, 1);

    mpfr_mpfi_set_inf(mpfr_y, mpfi_y, -1);

    test_point_input_unit(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);



    mpfr_mpfi_set_zero(mpfr_x, mpfi_x, -1);

    mpfr_mpfi_set_inf(mpfr_y, mpfi_y, -1);

    test_point_input_unit(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);



    mpfr_clear( mpfr_res );
    mpfr_clear( mpfr_x   );
    mpfr_clear( mpfr_y   );

    mpfi_clear( mpfi_res );
    mpfi_clear( mpfi_x   );
    mpfi_clear( mpfi_y   );
}



/* See `TEST_RATIO_EXP_MAX` for the range of the ratio of the inputs */

void test_large_ratio_per_prec(const mpfr_prec_t prec)
{
    mpfr_t mpfr_res, mpfr_x, mpfr_y;
    mpfi_t mpfi_res, mpfi_x, mpfi_y;

    mpfr_init2(mpfr_res , prec);
    mpfr_init2(mpfr_x   , prec);
    mpfr_init2(mpfr_y   , prec);

    mpfi_init2(mpfi_res , prec);
    mpfi_init2(mpfi_x   , prec);
    mpfi_init2(mpfi_y   , prec);



    mpfr_mpfi_set_si(mpfr_x, mpfi_x, 1, MPFR_RNDN);

    for (long i = -TEST_RATIO_EXP_MAX; i <= TEST_RATIO_EXP_MAX; i++)
    {
        mpfr_set_si_2exp(mpfr_y, 3, i, MPFR_RNDN);

        mpfi_set_fr(mpfi_y, mpfr_y);

        test_point_input_unit_half(mpfr_res, mpfr_x, mpfr_y, mpfi_res, mpfi_x, mpfi_y);
    }



    mpfr_clear( mpfr_res );
    mpfr_clear( mpfr_x   );
    mpfr_clear( mpfr_y   );

    mpfi_clear( mpfi_res );
    mpfi_clear( mpfi_x   );
    mpfi_clear( mpfi_y   );
}



/* The results for point inputs must be narrow enough to be used as references by other tests */

void test_point_input_width_per_prec(const mpfr_prec_t prec)
{
    mpfr_t diam;
    mpfi_t res, x, y;

    mpfr_init2(diam, prec);

    mpfi_init2(res , prec);
    mpfi_init2(x   , prec);
    mpfi_init2(y   , prec);



    for (long i = WIDTH_INPUT_MIN; i <= INPUT_MAX; i++)
    for (long j = WIDTH_INPUT_MIN; j <= INPUT_MAX; j++)
    {
        mpfi_set_si(x, i);
        mpfi_set_si(y, j);

        mpfi_agm(res, x, y);

        mpfi_diam_rel(diam, res);

        /* The limit is 2^5 in units of 2^(-prec). See `examples/demo_width.c` for the measured widths */

        assert( mpfr_cmp_ui_2exp(diam, 1, 5 - prec) <= 0 );
    }



    mpfr_clear( diam );

    mpfi_clear( res );
    mpfi_clear( x   );
    mpfi_clear( y   );
}



int main(void)
{
    for (int i = 0; i < TEST_PREC_LIST_LEN; i++)
    {
        test_point_input_per_prec(TEST_PREC_LIST[i]);
        test_point_input_width_per_prec(TEST_PREC_LIST[i]);

        test_large_ratio_per_prec(TEST_PREC_LIST[i]);
        test_large_ratio_per_prec(TEST_PREC_LIST[i] + TEST_REF_EXTRA_PREC);
    }

    for (int i = 0; i < TEST_LOW_PREC_LIST_LEN; i++)
    {
        test_large_ratio_per_prec(TEST_LOW_PREC_LIST[i]);
        test_large_ratio_per_prec(TEST_LOW_PREC_LIST[i] + TEST_REF_EXTRA_PREC);
    }

    return EXIT_SUCCESS;
}
