/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   canvas.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 18:04:37 by hboutale          #+#    #+#             */
/*   Updated: 2025/10/07 14:26:54 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CANVAS_H
#define CANVAS_H

#include "mlx.h"
#include <stdlib.h>

#define DestroyNotify 17
#define KeyPress 2
#define KeyRelease 3
#define ButtonPress 4
#define ButtonRelease 5
#define MotionNotify 6

typedef struct s_canvas
{
    void *mlx;
    void *win;
    void *img;
    int width;
    int height;
    char *addr;
    int bpp;
    int line_length;
    int endian;
} t_canvas;

t_canvas *create_canvas(int width, int height, char *title);
int destroy_canvas(t_canvas *canvas);
void canvas_loop(t_canvas *canvas);
void put_pixel(t_canvas *canvas, int x, int y, int color);
void draw(t_canvas *canvas);

// void		handle_key_event(int keycode, t_canvas *canvas);
// int			handle_mouse_event(int button, int x, int y, t_canvas *canvas);
void key_event(t_canvas *canvas, void (*func)(int, t_canvas *));
// void mouse_event(t_canvas *canvas, int (*func)(int, int, int, t_canvas *));
void loop_event(t_canvas *canvas, void (*func)(t_canvas *));
void close_event(t_canvas *canvas, int (*func)());

#endif