
/**
 * Tests the given condition, displaying if the test passed or panicking if
 * didn't.
 *
 * Parameters
 * ----------
 * result: int
 *      The result of the assertion
 */
void test(int result, char *caller, char *file, int line_number);

/**
 * Asserts that the given condition is true, panicking otherwise.
 *
 * Displays a nice error message if it happens to be `false`
 *
 * Parameters
 * ----------
 * result: int
 *      The result of the assertion
 * error: str
 *      The error name
 * msg: str
 *      The message explaining the error
 */
void assertion(int result, char *error, char *msg, char *caller, char *file,
               int line_number);

#ifdef __FUNCTION__
#define test(result) test(result, __FUNCTION__, __FILE__, __LINE__)
#define assertion(result, error, msg)                                          \
    assertion(result, error, msg, __FUNCTION__, __FILE__, __LINE__)
#else
#define test(result) test(result, __func__, __FILE__, __LINE__)
#define assertion(result, error, msg)                                          \
    assertion(result, error, msg, __func__, __FILE__, __LINE__)
#endif
