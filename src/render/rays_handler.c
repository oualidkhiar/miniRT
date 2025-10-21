/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rays_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-16 12:33:11 by Oukhiar           #+#    #+#             */
/*   Updated: 2025-10-16 12:33:11 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

void init_start_ray_position_x_y(t_ray *ray, t_camera *camera, int *x, int *y)
{
    ray->origin.cordinat[X] = camera->position[X];
    ray->origin.cordinat[Y] = camera->position[Y];
    ray->origin.cordinat[Z] = camera->position[Z];
    *x = 0;
    *y = 0;
}

vec3 get_ray_direction(t_render *render)
{
    vec3 dir;

    dir = add_vectors(
            add_vectors(
                vec_scale(
                        render->scene->camera->right, 
                        render->view.x_view_port
                    ).cordinat, 
                vec_scale(render->scene->camera->up, 
                    render->view.y_view_port
                    ).cordinat).cordinat, 
                    render->scene->camera->orientation
                );
    render->ray.direction = normalize(render->ray.direction.cordinat);
    return dir;
}
