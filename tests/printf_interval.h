#ifndef PRINTF_INTERVAL_H
#define PRINTF_INTERVAL_H

#include <mpfr.h>
#include <mpfi.h>

static inline int printf_interval(const char* name, mpfi_srcptr x)
{
    return mpfr_printf( "%s : [%Rf %Rf]\n", name, &(x->left), &(x->right) );
}

#endif /* PRINTF_INTERVAL_H */
