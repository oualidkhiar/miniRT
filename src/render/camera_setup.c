/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_setup.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 20:30:33 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 13:55:42 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

// get all orientation explained
// from file.rt we get only the forward direction 
// we use the standard initialization for up {0, 1 ,0}
// we calculate the right that will be the perpendicular to both up and forward we use cross function to calculate it

void get_all_orientations_for_camera(t_camera *camera)
{
    vec3 res;

    camera->up[X_CORDINATE] = 0.0f;
    camera->up[Y_CORDINATE] = 1.0f;
    camera->up[Z_CORDINATE] = 0.0f;
    res = cross(camera->orientation, camera->up);
    fill_array(camera->right, res.cordinat);
}

// this function calculate the mapped cordinate to both x and y from world space to view port space (camera space)

float mapintovewPort(float fov, int cord, char type)
{
    float fov_rad;
    float halfHeight;
    float aspect;

    fov_rad = convert_from_degree_to_radian(fov);
    halfHeight = tanf(fov_rad / 2.0f);
    aspect = (float)WIDTH / (float)HEIGHT;
    if (type == 'X') {
        return (((((cord + 0.5f) * (2.0f / (float)WIDTH)) - 1.0f) * aspect) * halfHeight);
    }
    return ((1.0f - ((cord + 0.5f) * (2.0f / (float)HEIGHT))) * halfHeight);
}
