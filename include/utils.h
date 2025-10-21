/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 18:36:07 by hboutale          #+#    #+#             */
/*   Updated: 2025/09/29 15:26:24 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

#include <stdlib.h>
// utils.c
void    exit_with_error(const char *message);
int     rgb(int r, int g, int b);
void *  ft_realloc(void *ptr, size_t old_size, size_t new_size);
void    free_array(char **array);
int ft_strcmp(const char *s1, const char *s2);
#endif