/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   canvas.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 18:07:39 by hboutale          #+#    #+#             */
/*   Updated: 2025/10/15 17:40:37 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/canvas.h"

t_canvas *create_canvas(int width, int height, char *title)
{
    t_canvas *canvas;

    canvas = malloc(sizeof(t_canvas));
    if (!canvas)
        return (NULL);
    canvas->mlx = mlx_init();
    if (!canvas->mlx)
    {
        free(canvas);
        return (NULL);
    }
    canvas->win = mlx_new_window(canvas->mlx, width, height, title);
    if (!canvas->win)
    {
        free(canvas->mlx);
        free(canvas);
        return (NULL);
    }
    canvas->img = mlx_new_image(canvas->mlx, width, height);
    if (!canvas->img)
    {
        mlx_destroy_window(canvas->mlx, canvas->win);
        free(canvas->mlx);
        free(canvas);
        return (NULL);
    }
    canvas->width = width;
    canvas->height = height;
    canvas->addr = mlx_get_data_addr(canvas->img, &canvas->bpp, &canvas->line_length, &canvas->endian);
    return (canvas);
}

int destroy_canvas(t_canvas *canvas)
{
    if (canvas->img)
        mlx_destroy_image(canvas->mlx, canvas->img);
    if (canvas->win)
        mlx_destroy_window(canvas->mlx, canvas->win);
    if (canvas->mlx)
        free(canvas->mlx);
    if (canvas)
        free(canvas);
    return (0);
}

void canvas_loop(t_canvas *canvas)
{
    mlx_loop(canvas->mlx);
}

void put_pixel(t_canvas *canvas, int x, int y, int color)
{
    char *dst;

    if (x < 0 || x >= canvas->width || y < 0 || y >= canvas->height)
        return;
    dst = canvas->addr + (y * canvas->line_length + x * (canvas->bpp / 8));
    *(unsigned int *)dst = color;
}

void draw(t_canvas *canvas)
{
    mlx_put_image_to_window(canvas->mlx, canvas->win, canvas->img, 0, 0);
}
