#include <stdio.h>

#include <mpfi.h>
#include <mpfi_io.h>

#include "mpfi_agm.h"

int main(void)
{
    mpfi_t x, y, res;

    mpfi_init2( x   , 53 );
    mpfi_init2( y   , 53 );
    mpfi_init2( res , 53 );

    mpfi_set_ui(x, 1);
    mpfi_set_ui(y, 2);
    mpfi_sqrt(y, y);

    mpfi_agm(res, x, y);

    mpfi_out_str(stdout, 10, 0, res);
    printf("\n");

    mpfi_clear( x   );
    mpfi_clear( y   );
    mpfi_clear( res );

    return 0;
}
