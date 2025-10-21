/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 20:56:07 by hboutale          #+#    #+#             */
/*   Updated: 2025/10/15 17:40:56 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/canvas.h"

// void mouse_event(t_canvas *canvas, int (*zoom_func)(int, int, int, t_canvas *))
// {
//     mlx_mouse_hook(canvas->win, zoom_func, canvas);
// }

// void loop_event(t_canvas *canvas, void (*func)(t_canvas *))
// {
//     mlx_loop_hook(canvas->mlx, func, canvas);
// }

void close_event(t_canvas *canvas, int (*func)())
{
    mlx_hook(canvas->win, DestroyNotify, 0, func, canvas);
}

// int call_target_function()
// {
    
// }


// void key_event(t_canvas *canvas, void (*func)(int, t_canvas *))
// {
//     mlx_key_hook(canvas->win, func, canvas);
// }