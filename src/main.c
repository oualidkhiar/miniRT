/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 18:42:12 by hboutale          #+#    #+#             */
/*   Updated: 2025/10/15 18:27:38 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./render/render.h"
#include "./event_handler/event.h"

int handle_close_window(void *canvas)
{
    (void)canvas;
    destroy_canvas(canvas);
    exit(0);
    return (0);
}

int main(int ac, char **av)
{
    t_canvas *canvas;
    t_scene *scene;
    t_render render;

    if (ac != 2)
        exit_with_error("Usage: ./miniRT <scene_file.rt>");
    scene = parse_file(av[1]);
    if (!scene)
        exit_with_error("Failed to parse scene file");
    canvas = create_canvas(WIDTH, HEIGHT, TITLE);
    if (!canvas)
        exit_with_error("Failed to create canvas");

    // set close event
    get_all_orientations_for_camera(scene->camera);
    render.canvas = canvas;
    render.scene = scene;
    mlx_mouse_hook(canvas->win, check_zoom_type, &render);
    mlx_key_hook(canvas->win, check_key_press, &render);
    close_event(canvas, handle_close_window);
    StartDrawing(&render);
    draw(canvas);
    canvas_loop(canvas);
    destroy_canvas(canvas);
    return (0);
}
