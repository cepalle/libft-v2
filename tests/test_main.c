#include "test_framework.h"

int	g_tests_run = 0;
int	g_tests_failed = 0;

int	main(void)
{
	run_ctype_tests();
	run_memory_tests();
	run_string_tests();
	run_io_tests();
	run_list_tests();
	run_queue_tests();
	run_gnl_tests();
	run_printf_tests();
	printf("\nSummary: %d assertions run, %d failed\n",
		g_tests_run, g_tests_failed);
	if (g_tests_failed != 0)
		return (1);
	return (0);
}
