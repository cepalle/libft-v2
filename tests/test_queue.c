#include <limits.h>
#include "test_framework.h"

void	run_queue_tests(void)
{
	t_queue	q;
	int		val;
	int		i;

	ASSERT_EQ_INT(0, ft_queue_init(NULL, 4));
	ASSERT_EQ_INT(1, ft_queue_init(&q, 2));
	ASSERT_EQ_INT(1, ft_queue_is_empty(&q));
	ASSERT_EQ_INT(0, ft_queue_pop(&q, &val));
	ASSERT_EQ_INT(0, ft_queue_peek(&q, &val));

	ASSERT_EQ_INT(1, ft_queue_push(&q, INT_MIN));
	ASSERT_EQ_INT(1, ft_queue_push(&q, 42));
	ASSERT_EQ_INT(0, ft_queue_is_empty(&q));
	ASSERT_EQ_INT(1, ft_queue_contains(&q, INT_MIN));
	ASSERT_EQ_INT(1, ft_queue_contains(&q, 42));
	ASSERT_EQ_INT(0, ft_queue_contains(&q, 99));

	ASSERT_EQ_INT(1, ft_queue_peek(&q, &val));
	ASSERT_EQ_INT(INT_MIN, val);
	ASSERT_EQ_INT(1, ft_queue_pop(&q, &val));
	ASSERT_EQ_INT(INT_MIN, val);
	ASSERT_EQ_INT(1, ft_queue_push(&q, 100));
	ASSERT_EQ_INT(1, ft_queue_push(&q, 200));
	ASSERT_EQ_INT(1, ft_queue_push(&q, 300));
	ASSERT_EQ_INT(1, ft_queue_push(&q, 400));
	ASSERT_EQ_INT(1, ft_queue_pop(&q, &val));
	ASSERT_EQ_INT(42, val);
	ASSERT_EQ_INT(1, ft_queue_pop(&q, &val));
	ASSERT_EQ_INT(100, val);
	ASSERT_EQ_INT(1, ft_queue_pop(&q, &val));
	ASSERT_EQ_INT(200, val);
	ASSERT_EQ_INT(1, ft_queue_pop(&q, &val));
	ASSERT_EQ_INT(300, val);
	ASSERT_EQ_INT(1, ft_queue_pop(&q, &val));
	ASSERT_EQ_INT(400, val);
	ASSERT_EQ_INT(1, ft_queue_is_empty(&q));

	for (i = 0; i < 100; i++)
		ASSERT_EQ_INT(1, ft_queue_push(&q, i));
	for (i = 0; i < 50; i++)
	{
		ASSERT_EQ_INT(1, ft_queue_pop(&q, &val));
		ASSERT_EQ_INT(i, val);
	}
	for (i = 100; i < 200; i++)
		ASSERT_EQ_INT(1, ft_queue_push(&q, i));
	for (i = 50; i < 200; i++)
	{
		ASSERT_EQ_INT(1, ft_queue_pop(&q, &val));
		ASSERT_EQ_INT(i, val);
	}
	ASSERT_EQ_INT(1, ft_queue_is_empty(&q));

	ft_queue_destroy(&q);
	ASSERT_TRUE(q.data == NULL);
	ASSERT_EQ_INT(1, ft_queue_is_empty(&q));
	printf("[PASS] queue\n");
}
