/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light_rotation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-16 13:58:44 by Oukhiar           #+#    #+#             */
/*   Updated: 2025-10-16 13:58:44 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "event.h"

void light_yaw(float light_pos[3], float angle)
{
    matrix4_4   z_mat_rot;

    z_mat_rot = get_z_rotation_matrix(angle);
    fill_array(
        light_pos, 
        transform_vector_by_matrix(
            z_mat_rot, 
            light_pos).cordinat
        );
}

void light_roll(float light_pos[3], float angle)
{
    matrix4_4   x_mat_rot;

    x_mat_rot = get_x_rotation_matrix(angle);
    fill_array(
        light_pos, 
        transform_vector_by_matrix(
            x_mat_rot, 
            light_pos).cordinat
        );
}

void light_pitch(float light_pos[3], float angle)
{
    matrix4_4   y_mat_rot;

    y_mat_rot = get_y_rotation_matrix(angle);
    fill_array(
        light_pos, 
        transform_vector_by_matrix(
            y_mat_rot, 
            light_pos).cordinat
        );
}