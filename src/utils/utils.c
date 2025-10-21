/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 18:37:26 by hboutale          #+#    #+#             */
/*   Updated: 2025/10/15 17:41:42 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/libft.h"
#include "../../include/constants.h"

void exit_with_error(char *message)
{
    ft_putendl_fd(message, 2);
    exit(EXIT_FAILURE);
}

int rgb(int r, int g, int b)
{
    return ((r << 16) | (g << 8) | b);
}

void *ft_realloc(void *ptr, size_t old_size, size_t new_size)
{
    void *new_ptr;

    if (new_size == 0)
    {
        free(ptr);
        return (NULL);
    }
    new_ptr = malloc(new_size);
    if (!new_ptr)
        return (NULL);
    if (ptr)
    {
        if (old_size < new_size)
            ft_memcpy(new_ptr, ptr, old_size);
        else
            ft_memcpy(new_ptr, ptr, new_size);
        free(ptr);
    }
    return (new_ptr);
}

void free_array(char **array)
{
    int i;

    if (!array)
        return;
    i = 0;
    while (array[i])
    {
        free(array[i]);
        i++;
    }
    free(array);
}

int ft_strcmp(const char *s1, const char *s2)
{
    while (*s1 && (*s1 == *s2))
    {
        s1++;
        s2++;
    }
    return (*(unsigned char *)s1 - *(unsigned char *)s2);
}

int ft_isprint(int c)
{
    return (c >= 32 && c <= 126);
}
