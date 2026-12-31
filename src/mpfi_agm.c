#include <stdbool.h>

#include "mpfi_agm.h"



/*
    Extra iterations allowed on top of the precision, so that low precisions can also converge.
    Each iteration roughly halves the exponent of the ratio of both means,
    so 64 iterations cover the whole range of the 64-bit exponent of MPFR.
*/
#define MPFI_AGM_EXTRA_ITERATIONS 64



inline static void mpfi_agm_set_nan(mpfi_ptr x)
{
    mpfr_set_nan( &( x->left  ) );
    mpfr_set_nan( &( x->right ) );
}



inline static void mpfi_agm_set_zero(mpfi_ptr x)
{
    mpfi_set_ui(x, 0);
}



/*
    A valid interval of MPFI has neither -0 as its left endpoint nor +0 as its right endpoint.
    https://gitlab.inria.fr/mpfi/mpfi/-/blob/1.5.4/mpfi/doc/mpfi.texi#L435-443
*/
static void mpfi_agm_normalize_zero(mpfi_ptr x)
{
    if ( mpfr_zero_p( &( x->left  ) ) ) mpfr_set_zero( &( x->left  ),  1 );
    if ( mpfr_zero_p( &( x->right ) ) ) mpfr_set_zero( &( x->right ), -1 );
}



/*
    The AGM of two different positive numbers is never exact.
    The return values of the internal operations cannot be used,
    because the result can be exact even if some of them were rounded.
*/
static bool mpfi_agm_is_exact(mpfr_srcptr res, mpfr_srcptr op1, mpfr_srcptr op2)
{
    if ( mpfr_zero_p(op1) || mpfr_zero_p(op2) ) return mpfr_zero_p(res);
    if ( mpfr_inf_p(op1)  || mpfr_inf_p(op2)  ) return mpfr_inf_p(res);

    return mpfr_equal_p(op1, op2) && mpfr_equal_p(res, op1);
}



int mpfi_agm(mpfi_ptr res, mpfi_srcptr op1, mpfi_srcptr op2)
{
    if( mpfi_nan_p(op1) || mpfi_nan_p(op2) )
    {
        mpfi_agm_set_nan(res); return MPFI_FLAGS_BOTH_ENDPOINTS_EXACT;
    }



    if( mpfi_is_zero(op1) )
    {
        if ( mpfi_inf_p(op2) )
        {
            mpfi_agm_set_nan(res);
        }
        else
        {
            mpfi_agm_set_zero(res);
        }

        return MPFI_FLAGS_BOTH_ENDPOINTS_EXACT;
    }

    if( mpfi_is_zero(op2) )
    {
        if ( mpfi_inf_p(op1) )
        {
            mpfi_agm_set_nan(res);
        }
        else
        {
            mpfi_agm_set_zero(res);
        }

        return MPFI_FLAGS_BOTH_ENDPOINTS_EXACT;
    }



    if ( (mpfr_sgn( &(op1->left) ) < 0) || (mpfr_sgn( &(op2->left) ) < 0) )
    {
        mpfi_agm_set_nan(res); return MPFI_FLAGS_BOTH_ENDPOINTS_EXACT;
    }



    const mpfr_prec_t mpfi_prec = mpfi_get_prec(res);

    bool is_converged = false;

    int inexact = MPFI_FLAGS_BOTH_ENDPOINTS_EXACT;

    mpfi_t hull, hull_prev, res_a, res_a_prev, res_g, res_g_prev, tmp_a, tmp_g;



    mpfi_init2( hull            , mpfi_prec );
    mpfi_init2( hull_prev       , mpfi_prec );
    mpfi_init2( res_a           , mpfi_prec );
    mpfi_init2( res_a_prev      , mpfi_prec );
    mpfi_init2( res_g           , mpfi_prec );
    mpfi_init2( res_g_prev      , mpfi_prec );
    mpfi_init2( tmp_a           , mpfi_prec );
    mpfi_init2( tmp_g           , mpfi_prec );



    mpfi_set(res_a_prev, op1);
    mpfi_set(res_g_prev, op2);

    mpfi_union(hull_prev, res_a_prev, res_g_prev);



    for (mpfr_prec_t i = 0; i < mpfi_prec + MPFI_AGM_EXTRA_ITERATIONS; i++)
    {
        mpfi_agm_step_tmp(res_a, res_g, tmp_a, tmp_g, res_a_prev, res_g_prev);

        /*
            The hull of both means always encloses the AGM.
            The intersection with the previous hull discards the growth caused by rounding errors.
        */

        mpfi_union(hull, res_a, res_g);
        mpfi_intersect(hull, hull, hull_prev);

        /* Do not stop at the overlap of both means, because those of wide inputs overlap before they converge */

        is_converged =
            mpfr_equal_p( &( hull->left  ), &( hull_prev->left  ) ) &&
            mpfr_equal_p( &( hull->right ), &( hull_prev->right ) );

        if (is_converged) break;

        mpfi_set(hull_prev, hull);
        mpfi_set(res_a_prev, res_a);
        mpfi_set(res_g_prev, res_g);
    }



    if (is_converged)
    {
        /* `res` can be the same variable as `op1` or `op2`, so that this must precede the assignment to `res` */

        if ( !mpfi_agm_is_exact( &( hull->left  ), &( op1->left  ), &( op2->left  ) ) ) inexact += MPFI_FLAGS_LEFT_ENDPOINT_INEXACT;
        if ( !mpfi_agm_is_exact( &( hull->right ), &( op1->right ), &( op2->right ) ) ) inexact += MPFI_FLAGS_RIGHT_ENDPOINT_INEXACT;

        mpfi_set(res, hull);

        /* The left endpoint is -0 if that of an operand is -0 */

        mpfi_agm_normalize_zero(res);
    }
    else
    {
        mpfi_agm_set_nan(res);
    }



    mpfi_clear( hull            );
    mpfi_clear( hull_prev       );
    mpfi_clear( res_a           );
    mpfi_clear( res_a_prev      );
    mpfi_clear( res_g           );
    mpfi_clear( res_g_prev      );
    mpfi_clear( tmp_a           );
    mpfi_clear( tmp_g           );



    return inexact;
}



void mpfi_agm_step(mpfi_ptr res_a, mpfi_ptr res_g, mpfi_srcptr op1, mpfi_srcptr op2)
{
    mpfi_t tmp_a, tmp_g;

    mpfi_init2(tmp_a, mpfi_get_prec(res_a));
    mpfi_init2(tmp_g, mpfi_get_prec(res_g));

    mpfi_agm_step_tmp(res_a, res_g, tmp_a, tmp_g, op1, op2);

    mpfi_clear(tmp_a);
    mpfi_clear(tmp_g);
}



void mpfi_agm_step_tmp(mpfi_ptr res_a, mpfi_ptr res_g, mpfi_ptr tmp_a, mpfi_ptr tmp_g, mpfi_srcptr op1, mpfi_srcptr op2)
{
    /* STEP.1 compute both intermediates */

    mpfr_add(&( tmp_a->left  ), &( op1->left  ), &( op2->left  ), MPFR_RNDD);
    mpfr_add(&( tmp_a->right ), &( op1->right ), &( op2->right ), MPFR_RNDU);

    mpfr_mul(&( tmp_g->left  ), &( op1->left  ), &( op2->left  ), MPFR_RNDD);
    mpfr_mul(&( tmp_g->right ), &( op1->right ), &( op2->right ), MPFR_RNDU);



    /* STEP.2.1 compute the arithmetic mean */

    mpfr_div_ui(&( res_a->left  ), &( tmp_a->left  ), 2UL, MPFR_RNDD);
    mpfr_div_ui(&( res_a->right ), &( tmp_a->right ), 2UL, MPFR_RNDU);



    /* STEP.2.2 compute the geometric mean */

    mpfr_sqrt(&( res_g->left  ), &( tmp_g->left  ), MPFR_RNDD);
    mpfr_sqrt(&( res_g->right ), &( tmp_g->right ), MPFR_RNDU);



    /* STEP.3 normalize the zeros, because e.g. the product of two -0 is +0 */

    mpfi_agm_normalize_zero(res_a);
    mpfi_agm_normalize_zero(res_g);
}
