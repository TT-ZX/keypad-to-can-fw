#ifndef ASSERT_H
#define ASSERT_H

#include <assert.h>

/**
 * @brief   Report and act on assert failures 
 * 
 * @param file          Name of file with assert failure.
 * @param line          Line number of assert failure.
 * @param func          Function name with assert failure.
 * @param failedexpr    Failed assert expression.
 */
void __assert_func(const char *file, int line, const char *func, const char *failedexpr);

#endif // ASSERT_H