#ifndef MPFI_AGM_TEST_PREC_H
#define MPFI_AGM_TEST_PREC_H

#include <mpfr.h>

static const mpfr_prec_t TEST_PREC_LIST[] = {53, 113, 237};

static const int TEST_PREC_LIST_LEN = sizeof(TEST_PREC_LIST) / sizeof(TEST_PREC_LIST[0]);

static const mpfr_prec_t TEST_LOW_PREC_LIST[] = {2, 3, 10, 24};

static const int TEST_LOW_PREC_LIST_LEN = sizeof(TEST_LOW_PREC_LIST) / sizeof(TEST_LOW_PREC_LIST[0]);

/* The ratio of the inputs ranges from about 2^(-TEST_RATIO_EXP_MAX) to about 2^TEST_RATIO_EXP_MAX */
static const long TEST_RATIO_EXP_MAX = 1000;

#endif /*  MPFI_AGM_TEST_PREC_H */
