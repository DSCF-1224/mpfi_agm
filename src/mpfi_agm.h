/**
    @file
    @brief Arithmetic-geometric mean (AGM) of MPFI intervals
*/

#ifndef MPFI_AGM_H
#define MPFI_AGM_H

#include <stdbool.h>

#include <mpfi.h>



/**
    @brief Compute an interval that encloses the AGM of every pair of points of two intervals

    The precision of `res` is used for the whole computation.

    Both endpoints of `res` are set to NaN if

    - `op1` or `op2` has a NaN endpoint,
    - `op1` or `op2` has a negative left endpoint, and neither of them is [0, 0],
    - one of them is [0, 0], and the other has an infinite endpoint,
    - one of them has 0 as its left endpoint, and the other is [+inf, +inf], or
    - the iteration does not converge within its limit.

    If one of them is [0, 0] and the other is finite, `res` is set to [0, 0], even if the other has negative endpoints.

    @param[out] res The result
    @param[in]  op1 The first operand
    @param[in]  op2 The second operand

    @return The exactness of both endpoints of `res`, as the functions of MPFI do. It is 0 if they are NaN.

    @note The same variable can be used for `res`, `op1` and `op2`.

    @note `res` is a valid but wide enclosure if the product of the operands overflows or underflows.

    @note The inexact flag of MPFR does not tell whether `res` is exact, because it is also set by rounding intermediate results.
    For example, if `op1` and `op2` are the same point, and the precision of `res` is not lower than theirs,
    `res` is exact, but the flag is set if the product of the operands was rounded.
    The return value tells the exactness of each endpoint, because it is determined from the operands and `res`, not from the flag.

    @note The overflow and underflow flags of MPFR can also be set by the product of the operands, even if `res` neither overflows nor underflows.
    The return value does not tell whether this happened.
*/
int mpfi_agm(mpfi_ptr res, mpfi_srcptr op1, mpfi_srcptr op2);

/**
    @brief Compute one step of the AGM iteration: the arithmetic mean and the geometric mean of two intervals

    @param[out] res_a The arithmetic mean
    @param[out] res_g The geometric mean
    @param[in]  op1   The first operand
    @param[in]  op2   The second operand

    @pre No endpoint of `op1` and `op2` is negative. This is not checked.
    @pre `res_a` and `res_g` are different variables.

    @note `res_a` and `res_g` can be the same variables as `op1` and `op2`.
*/
void mpfi_agm_step(mpfi_ptr res_a, mpfi_ptr res_g, mpfi_srcptr op1, mpfi_srcptr op2);

/**
    @brief Do the same as mpfi_agm_step() with temporaries given by the caller

    This avoids allocating temporaries in every step of an iteration.

    @param[out] res_a The arithmetic mean
    @param[out] res_g The geometric mean
    @param[out] tmp_a A temporary for the sum of the operands
    @param[out] tmp_g A temporary for the product of the operands
    @param[in]  op1   The first operand
    @param[in]  op2   The second operand

    @pre No endpoint of `op1` and `op2` is negative. This is not checked.
    @pre `res_a`, `res_g`, `tmp_a` and `tmp_g` are different variables.
    @pre `tmp_a` and `tmp_g` are different variables from `op1` and `op2`. Otherwise, the results can be wrong.

    @note `res_a` and `res_g` can be the same variables as `op1` and `op2`.
*/
void mpfi_agm_step_tmp(mpfi_ptr res_a, mpfi_ptr res_g, mpfi_ptr tmp_a, mpfi_ptr tmp_g, mpfi_srcptr op1, mpfi_srcptr op2);

#endif /* MPFI_AGM_H */
