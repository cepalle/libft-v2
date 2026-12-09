#include <stdlib.h>
#include "test_framework.h"

static void	lst_upper(void *content)
{
	char	*s;

	s = (char *)content;
	while (*s)
	{
		*s = (char)ft_toupper((unsigned char)*s);
		s++;
	}
}

static void	*lst_dup_wrap(void *content)
{
	char	*src;
	char	*res;

	src = (char *)content;
	res = ft_strjoin("[", src);
	if (!res)
		return (NULL);
	src = ft_strjoin(res, "]");
	free(res);
	return (src);
}

void	run_list_tests(void)
{
	t_list	*head;
	t_list	*mapped;
	t_list	*node;

	head = NULL;
	ASSERT_EQ_INT(0, ft_lstsize(head));
	ASSERT_TRUE(ft_lstlast(head) == NULL);

	ft_lstadd_back(&head, ft_lstnew(ft_strdup("mid")));
	ft_lstadd_front(&head, ft_lstnew(ft_strdup("head")));
	ft_lstadd_back(&head, ft_lstnew(ft_strdup("tail")));
	ASSERT_EQ_INT(3, ft_lstsize(head));
	ASSERT_EQ_STR("head", (char *)head->content);
	ASSERT_EQ_STR("tail", (char *)ft_lstlast(head)->content);

	ft_lstiter(head, lst_upper);
	ASSERT_EQ_STR("HEAD", (char *)head->content);
	ASSERT_EQ_STR("MID", (char *)head->next->content);
	ASSERT_EQ_STR("TAIL", (char *)head->next->next->content);

	mapped = ft_lstmap(head, lst_dup_wrap, free);
	ASSERT_EQ_INT(3, ft_lstsize(mapped));
	ASSERT_EQ_STR("[HEAD]", (char *)mapped->content);
	ASSERT_EQ_STR("[MID]", (char *)mapped->next->content);
	ASSERT_EQ_STR("[TAIL]", (char *)mapped->next->next->content);

	node = ft_lstnew(ft_strdup("one"));
	ft_lstdelone(node, free);
	ft_lstclear(&head, free);
	ft_lstclear(&mapped, free);
	ASSERT_TRUE(head == NULL);
	ASSERT_TRUE(mapped == NULL);
	ASSERT_TRUE(ft_lstmap(NULL, lst_dup_wrap, free) == NULL);
	printf("[PASS] list\n");
}
