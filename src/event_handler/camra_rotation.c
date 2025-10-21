/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camra_rotation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 20:19:44 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/14 20:19:47 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "event.h"

void camera_pitch(t_camera *camera, float angle)
{
    matrix4_4 rotation;

    rotation = get_axis_rotation_matrix(
        vec3_from_array(camera->right),
        angle
    );
    fill_array(camera->orientation, transform_vector_by_matrix(rotation, camera->orientation).cordinat);
    fill_array(camera->up, transform_vector_by_matrix(rotation, camera->up).cordinat);
    fill_array(camera->orientation, normalize(camera->orientation).cordinat);
    fill_array(camera->up, normalize(camera->up).cordinat);
}
// rotate around up vector
// it means oriantation and right will rotated by an angle around up
void camera_yaw(t_camera *camera, float angle)
{
    matrix4_4 rotation;

    rotation = get_axis_rotation_matrix(
        vec3_from_array(camera->up), 
        angle
    );
    fill_array(camera->orientation, transform_vector_by_matrix(rotation, camera->orientation).cordinat);
    fill_array(camera->right, transform_vector_by_matrix(rotation, camera->right).cordinat);
    fill_array(camera->orientation, normalize(camera->orientation).cordinat);
    fill_array(camera->right, normalize(camera->right).cordinat);
}
// rotate around forward (orientation)
// it means right and up will rotated around orientation
void camera_roll(t_camera *camera, float angle)
{
    matrix4_4 rotation;

    rotation = get_axis_rotation_matrix(
        vec3_from_array(camera->orientation), 
        angle
    );
    fill_array(camera->right, transform_vector_by_matrix(rotation, camera->right).cordinat);
    fill_array(camera->up, transform_vector_by_matrix(rotation, camera->up).cordinat);
    fill_array(camera->right, normalize(camera->right).cordinat);
    fill_array(camera->up, normalize(camera->up).cordinat);
}
