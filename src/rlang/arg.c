#include "rlang.h"

extern int cci_arg_match(
    r_obj* arg,
    r_obj* values,
    struct r_lazy error_arg,
    struct r_lazy error_call
);

int (*r_arg_match)(
    r_obj* arg,
    r_obj* values,
    struct r_lazy error_arg,
    struct r_lazy error_call
) = &cci_arg_match;
