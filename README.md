# mpfi_agm

A C library that computes the [arithmetic-geometric mean](https://en.wikipedia.org/wiki/Arithmetic%E2%80%93geometric_mean) (AGM) of intervals of [MPFI](https://gitlab.inria.fr/mpfi/mpfi).

The result encloses the AGM of every pair of points of the two input intervals.

## Requirements

- A C compiler (tested with [GCC](https://gcc.gnu.org/) and [Clang](https://clang.llvm.org/))
- [CMake](https://cmake.org/) 3.18 or later
- pkg-config
- [GMP](https://gmplib.org/)
- [MPFR](https://www.mpfr.org/)
- [MPFI](https://perso.ens-lyon.fr/nathalie.revol/software.html)

On Ubuntu, they can be installed by

```sh
sudo apt-get install build-essential cmake pkg-config libmpfi-dev
```

## Build and test

```sh
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --build build --target test
```

`CMAKE_BUILD_TYPE` must be `Debug` or `Release`.

## Usage

This example encloses the AGM of 1 and the square root of 2.

```c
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
```

This is [`examples/demo_usage.c`](examples/demo_usage.c). After building the library, it can be compiled and run by

```sh
cc -Isrc examples/demo_usage.c build/libmpfi_agm.a -lmpfi -lmpfr -lgmp -o demo_usage
./demo_usage
```

It prints an enclosure such as

```
[1.1981402347355918e0,1.1981402347355930e0]
```

[`src/mpfi_agm.h`](src/mpfi_agm.h) describes the functions, including the return value and the results for zero, negative and infinite inputs.

## License

[MIT License](LICENSE)
