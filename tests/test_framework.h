#ifndef TEST_FRAMEWORK_H
# define TEST_FRAMEWORK_H

# include <stdio.h>
# include <string.h>
# include <stddef.h>
# include "libft.h"

extern int	g_tests_run;
extern int	g_tests_failed;

# define ASSERT_TRUE(cond) do { \
	g_tests_run++; \
	if (!(cond)) { \
		g_tests_failed++; \
		fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
	} \
} while (0)

# define ASSERT_EQ_INT(exp, act) do { \
	int _e = (exp); \
	int _a = (act); \
	g_tests_run++; \
	if (_e != _a) { \
		g_tests_failed++; \
		fprintf(stderr, "FAIL %s:%d: expected %d, got %d\n", \
			__FILE__, __LINE__, _e, _a); \
	} \
} while (0)

# define ASSERT_EQ_SIZE(exp, act) do { \
	size_t _e = (exp); \
	size_t _a = (act); \
	g_tests_run++; \
	if (_e != _a) { \
		g_tests_failed++; \
		fprintf(stderr, "FAIL %s:%d: expected %zu, got %zu\n", \
			__FILE__, __LINE__, _e, _a); \
	} \
} while (0)

# define ASSERT_EQ_STR(exp, act) do { \
	const char *_e = (exp); \
	const char *_a = (act); \
	g_tests_run++; \
	if ((_e == NULL) != (_a == NULL) || (_e && strcmp(_e, _a) != 0)) { \
		g_tests_failed++; \
		fprintf(stderr, "FAIL %s:%d: expected \"%s\", got \"%s\"\n", \
			__FILE__, __LINE__, _e ? _e : "(null)", _a ? _a : "(null)"); \
	} \
} while (0)

# define ASSERT_EQ_MEM(exp, act, len) do { \
	size_t _l = (len); \
	g_tests_run++; \
	if (memcmp((exp), (act), _l) != 0) { \
		g_tests_failed++; \
		fprintf(stderr, "FAIL %s:%d: memory mismatch (%zu bytes)\n", \
			__FILE__, __LINE__, _l); \
	} \
} while (0)

void	run_ctype_tests(void);
void	run_memory_tests(void);
void	run_string_tests(void);
void	run_io_tests(void);
void	run_list_tests(void);
void	run_queue_tests(void);
void	run_gnl_tests(void);
void	run_printf_tests(void);

#endif
