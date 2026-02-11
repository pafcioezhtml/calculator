#ifndef CALC_BRIDGE_H
#define CALC_BRIDGE_H

#ifdef __cplusplus
extern "C" {
#endif

/// Evaluate a mathematical expression.
/// On success: returns a heap-allocated result string (caller must free()), *error is set to NULL.
/// On failure: returns NULL, *error is set to a heap-allocated error message (caller must free()).
char* calc_eval(const char* expr, char** error);

#ifdef __cplusplus
}
#endif

#endif
