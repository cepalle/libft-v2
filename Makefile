# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: cepalle <cepalle@student.42lyon.fr>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/09 22:35:00 by cepalle           #+#    #+#              #
#    Updated: 2026/12/09 22:35:00 by cepalle          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= libft.a
CC			?= cc
AR			= ar rcs
CFLAGS		?= -Wall -Wextra -Werror
DEPFLAGS	= -MMD -MP

INCDIR		= includes
SRCDIR		= srcs
OBJDIR		= objs
TESTDIR		= tests
TESTBIN		= $(TESTDIR)/test_libft

CTYPE_SRCS	= $(addprefix ctype/, \
				ft_isalpha.c ft_isdigit.c ft_isalnum.c ft_isascii.c \
				ft_isprint.c ft_isblank.c ft_isspace.c ft_toupper.c \
				ft_tolower.c)

MEM_SRCS	= $(addprefix memory/, \
				ft_memset.c ft_bzero.c ft_memcpy.c ft_memccpy.c \
				ft_memmove.c ft_memchr.c ft_memcmp.c ft_calloc.c \
				ft_memalloc.c ft_memdel.c ft_realloc.c)

STR_SRCS	= $(addprefix string/, \
				ft_strlen.c ft_strnlen.c ft_strdup.c ft_strndup.c \
				ft_strlcpy.c ft_strlcat.c ft_strchr.c ft_strrchr.c \
				ft_strnstr.c ft_strcmp.c ft_strncmp.c ft_strequ.c \
				ft_strnequ.c ft_strnew.c ft_strdel.c ft_strclr.c \
				ft_striter.c ft_striteri.c ft_strmap.c ft_strmapi.c \
				ft_substr.c ft_strjoin.c ft_strtrim.c ft_split.c \
				ft_itoa.c ft_atoi.c ft_atoi_safe.c ft_free_tabchar.c \
				ft_lentabchar.c)

IO_SRCS		= $(addprefix io/, \
				ft_putchar_fd.c ft_putstr_fd.c ft_putendl_fd.c \
				ft_putnbr_fd.c ft_putchar.c ft_putstr.c ft_putendl.c \
				ft_putnbr.c ft_free_print_exit.c)

LIST_SRCS	= $(addprefix list/, \
				ft_lstnew.c ft_lstadd_front.c ft_lstsize.c ft_lstlast.c \
				ft_lstadd_back.c ft_lstdelone.c ft_lstclear.c \
				ft_lstiter.c ft_lstmap.c)

QUEUE_SRCS	= $(addprefix queue/, \
				ft_queue_core.c ft_queue_ops.c)

GNL_SRCS	= $(addprefix gnl/, \
				get_next_line.c get_next_line_utils.c)

PRINTF_SRCS	= $(addprefix printf/, \
				ft_printf.c pf_buffer.c pf_parse.c pf_dispatch.c \
				pf_num_utils.c pf_format_int.c pf_format_uint.c \
				pf_format_ptr.c pf_format_char.c pf_format_str.c \
				pf_utf8.c)

SRCS_REL	= $(CTYPE_SRCS) $(MEM_SRCS) $(STR_SRCS) $(IO_SRCS) \
				$(LIST_SRCS) $(QUEUE_SRCS) $(GNL_SRCS) $(PRINTF_SRCS)
SRCS		= $(addprefix $(SRCDIR)/, $(SRCS_REL))
OBJS		= $(addprefix $(OBJDIR)/, $(SRCS_REL:.c=.o))
DEPS		= $(OBJS:.o=.d)

TEST_SRCS	= $(addprefix $(TESTDIR)/, \
				test_main.c test_ctype.c test_memory.c test_string.c \
				test_io.c test_list.c test_queue.c test_gnl.c test_printf.c)

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -I$(INCDIR) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(TESTBIN)

fclean: clean
	rm -f $(NAME)

re: fclean all

test: $(NAME)
	$(CC) $(CFLAGS) -I$(INCDIR) $(TEST_SRCS) $(NAME) -o $(TESTBIN)
	./$(TESTBIN)

asan:
	$(MAKE) fclean
	$(MAKE) CFLAGS="-Wall -Wextra -Werror -g3 -fsanitize=address,undefined" test

norm:
	norminette $(INCDIR) $(SRCDIR)

-include $(DEPS)

.PHONY: all clean fclean re test asan norm
