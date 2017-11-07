cmake_minimum_required(VERSION 3.8)
project(libft)

set(CMAKE_C_STANDARD 11)

set(SOURCE_FILES libft.h ft_memalloc.c ft_memdel.c ft_strnew.c ft_strclr.c ft_striter.c "ft_striteri .c" ft_strmap.c ft_strlen.c ft_strmapi.c ft_strequ.c ft_strcmp.c ft_strncmp.c ft_strnequ.c ft_strsub.c ft_strncpy.c ft_strcpy.c ft_strjoin.c ft_strtrim.c ft_strsplit.c)
add_library(libft ${SOURCE_FILES})