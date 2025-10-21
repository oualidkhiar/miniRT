/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zoom_out_in.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 17:50:33 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 18:15:34 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "event.h"

void zoom_in(t_render *render, int mouse_x, int mouse_y)
{
    t_scene *scene = render->scene;
    vec3 ray_dir;
    float u;
    float v;

    u = mapintovewPort(scene->camera->fov, mouse_x, 'X');
    v = mapintovewPort(scene->camera->fov, mouse_y, 'Y');
    ray_dir.cordinat[X] = scene->camera->orientation[X] + 
                          u * scene->camera->right[X] + 
                          v * scene->camera->up[X];
    ray_dir.cordinat[Y] = scene->camera->orientation[Y] + 
                          u * scene->camera->right[Y] + 
                          v * scene->camera->up[Y];
    ray_dir.cordinat[Z] = scene->camera->orientation[Z] + 
                          u * scene->camera->right[Z] + 
                          v * scene->camera->up[Z];
    ray_dir = normalize(ray_dir.cordinat);
    scene->camera->position[X] += ray_dir.cordinat[X] * ZOOM_FACTOR;
    scene->camera->position[Y] += ray_dir.cordinat[Y] * ZOOM_FACTOR;
    scene->camera->position[Z] += ray_dir.cordinat[Z] * ZOOM_FACTOR;
    StartDrawing(render);
    draw(render->canvas);
}


void zoom_out(t_render *render, int mouse_x, int mouse_y)
{
    t_scene *scene = render->scene;
    vec3 ray_dir;
    float u;
    float v;

    u = mapintovewPort(scene->camera->fov, mouse_x, 'X');
    v = mapintovewPort(scene->camera->fov, mouse_y, 'Y');
    ray_dir.cordinat[X] = scene->camera->orientation[X] + 
                          u * scene->camera->right[X] + 
                          v * scene->camera->up[X];
    ray_dir.cordinat[Y] = scene->camera->orientation[Y] + 
                          u * scene->camera->right[Y] + 
                          v * scene->camera->up[Y];
    ray_dir.cordinat[Z] = scene->camera->orientation[Z] + 
                          u * scene->camera->right[Z] + 
                          v * scene->camera->up[Z];
    ray_dir = normalize(ray_dir.cordinat);
    scene->camera->position[X] -= ray_dir.cordinat[X] * ZOOM_FACTOR;
    scene->camera->position[Y] -= ray_dir.cordinat[Y] * ZOOM_FACTOR;
    scene->camera->position[Z] -= ray_dir.cordinat[Z] * ZOOM_FACTOR;
    StartDrawing(render);
    draw(render->canvas);
}

int check_zoom_type(int mouse_movement, int x, int y, void *param)
{
    t_render *render = (t_render *)param;
    
    if (mouse_movement == 4)
        zoom_in(render, x, y);
    else if (mouse_movement == 5)
        zoom_out(render, x, y);
    return (0);
}
