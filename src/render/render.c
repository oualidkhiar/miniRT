/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 20:29:37 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 14:12:39 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

void draw_intersect(t_render *render, int x, int y, t_object *clossest_obj)
{
    vec3 light_direction;
    t_scene *scene = render->scene;

    light_direction = normalize(sub_vectors(scene->light->position, render->ray_info.hit_point.cordinat).cordinat);
    render->color.intensity = fmaxf(0.0f, dot(render->ray_info.normal.cordinat, light_direction.cordinat));
    render->color = get_color_intersection(scene, render->color.intensity, clossest_obj);
    put_pixel(render->canvas, x, y, clamp_to_rgb(render->color.r * 255, render->color.g * 255, render->color.b * 255));
}

void draw_background(t_render *render, int x, int y)
{
    render->color = get_color_background(render->scene->ambient);
    put_pixel(
            render->canvas, x, y, 
            clamp_to_rgb(
                render->color.r * 255, 
                render->color.g * 255, 
                render->color.b * 255
            )
        );
}

void starting_init(hitinfo *hit, t_list **obj_list, t_render *render)
{
    render->ray.direction = get_ray_direction(render);
    (*obj_list) = render->scene->objects;
    render->ray_info.did_hit_obj = 0;
    hit->did_hit_obj = 0;
    hit->dst = INFINITY;
}

void check_all_object(t_render *render, t_list **obj_list, hitinfo *best_hit, t_object **clossest_obj)
{
    t_object *obj;

    obj = (t_object *)((*obj_list)->content);
    if (obj->type == SPHERE)
        render->ray_info = sphere_intersect(render->ray, (t_sphere *)(obj->data));
    else if (obj->type == PLANE)
        render->ray_info = plane_intersect(render->ray, (t_plane *)(obj->data));
    else if (obj->type == CYLINDER)
        render->ray_info = cylinder_intersect(render->ray, (t_cylinder *)(obj->data));
    if (render->ray_info.did_hit_obj && render->ray_info.dst < best_hit->dst)
    {
        *clossest_obj = obj;
        *best_hit = render->ray_info;
    }
    *obj_list = (*obj_list)->next;
}

void StartDrawing(t_render *render)
{
    t_object *closset_obj;
    t_list *obj_list;
    hitinfo best_hit; // this variable will always hold the clossest object hit
    int x;
    int y;

    init_start_ray_position_x_y(&render->ray, render->scene->camera, &x, &y);
    while (y < HEIGHT)
    {
        render->view.y_view_port = mapintovewPort(render->scene->camera->fov, y, 'Y');
        x = 0;
        while (x < WIDTH)
        {
            render->view.x_view_port = mapintovewPort(render->scene->camera->fov, x, 'X');
            starting_init(&best_hit, &obj_list, render);
            while (obj_list)
                check_all_object(render, &obj_list, &best_hit, &closset_obj);
            if (best_hit.did_hit_obj)
                render->ray_info = best_hit;
            if (render->ray_info.did_hit_obj)
                draw_intersect(render, x, y, closset_obj);
            else
                draw_background(render, x, y);
            x++;
        }
        y++;
    }
}
