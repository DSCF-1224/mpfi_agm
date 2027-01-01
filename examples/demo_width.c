#include <stdio.h>
#include <stdlib.h>

#include <mpfr.h>
#include <mpfi.h>
#include "../src/mpfi_agm.h"
#include "../tests/mpfi_agm_test_prec.h"



/*
    Measure the width of `mpfi_agm` for point inputs.
    The width is relative to the value, and shown in units of 2^(-prec).
    This is the basis of the upper limit used in `tests/check_point_input.c`.
*/



static const long INPUT_MIN = 1;
static const long INPUT_MAX = 5;

static const mpfr_prec_t SWEEP_PREC_MIN =   24;
static const mpfr_prec_t SWEEP_PREC_MAX = 1024;



static double measure_width(const mpfr_prec_t prec, const long x, const long y)
{
    mpfr_t diam;
    mpfi_t res, mpfi_x, mpfi_y;

    mpfr_init2( diam   , prec );
    mpfi_init2( res    , prec );
    mpfi_init2( mpfi_x , prec );
    mpfi_init2( mpfi_y , prec );



    mpfi_set_si(mpfi_x, x);
    mpfi_set_si(mpfi_y, y);

    mpfi_agm(res, mpfi_x, mpfi_y);

    mpfi_diam_rel(diam, res);

    mpfr_mul_2si(diam, diam, prec, MPFR_RNDU);

    const double width = mpfr_get_d(diam, MPFR_RNDU);



    mpfr_clear( diam   );
    mpfi_clear( res    );
    mpfi_clear( mpfi_x );
    mpfi_clear( mpfi_y );

    return width;
}



static void print_table(const mpfr_prec_t prec)
{
    double width_max = 0.0;

    printf("prec %ld\n", (long) prec);

    for (long x = INPUT_MIN; x <= INPUT_MAX; x++)
    {
        for (long y = INPUT_MIN; y <= INPUT_MAX; y++)
        {
            const double width = measure_width(prec, x, y);

            printf(" %6.2f", width);

            if (width > width_max) width_max = width;
        }

        printf("\n");
    }

    printf("max %.2f\n\n", width_max);
}



static void print_sweep(void)
{
    double width_max = 0.0;

    long x_max = 0;
    long y_max = 0;

    mpfr_prec_t prec_max = 0;

    for (mpfr_prec_t prec = SWEEP_PREC_MIN; prec <= SWEEP_PREC_MAX; prec++)
    for (long x = INPUT_MIN; x <= INPUT_MAX; x++)
    for (long y = INPUT_MIN; y <= INPUT_MAX; y++)
    {
        const double width = measure_width(prec, x, y);

        if (width > width_max)
        {
            width_max = width;
            prec_max  = prec;
            x_max     = x;
            y_max     = y;
        }
    }

    printf("prec %ld to %ld\n", (long) SWEEP_PREC_MIN, (long) SWEEP_PREC_MAX);
    printf("max %.2f at prec %ld, x = %ld, y = %ld\n", width_max, (long) prec_max, x_max, y_max);
}



int main(void)
{
    for (int i = 0; i < TEST_PREC_LIST_LEN; i++)
    {
        print_table(TEST_PREC_LIST[i]);
    }

    print_sweep();

    return EXIT_SUCCESS;
}
