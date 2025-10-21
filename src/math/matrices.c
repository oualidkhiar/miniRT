/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrices.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 09:54:41 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/14 20:17:25 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "matrices.h"

vector4 init_rows(float x, float y, float z, float w)
{
    vector4 ret;

    ret.cordinate[X_CORDINATE] = x;
    ret.cordinate[Y_CORDINATE] = y;
    ret.cordinate[Z_CORDINATE] = z;
    ret.cordinate[HOMOGENEOUS_CORDINATE] = w;
    return ret;
}

matrix4_4 get_translation_matrix(float tx, float ty, float tz)
{
    matrix4_4 ret;

    ret.matrix[ROW_1] = init_rows(1.0f, 0.0f, 0.0f, tx);
    ret.matrix[ROW_2] = init_rows(0.0f, 1.0f, 0.0f, ty);
    ret.matrix[ROW_3] = init_rows(0.0f, 0.0f, 1.0f, tz);
    ret.matrix[ROW_4] = init_rows(0.0f, 0.0f, 0.0f, 1.0f);
    return ret;
}

matrix4_4 get_x_rotation_matrix(float theta)
{
    matrix4_4 ret;

    ret.matrix[ROW_1] = init_rows(1.0f, 0.0f, 0.0f, 0.0f);
    ret.matrix[ROW_2] = init_rows(0.0f, cos(theta), -sin(theta), 0.0f);
    ret.matrix[ROW_3] = init_rows(0.0f, sin(theta), cos(theta), 0.0f);
    ret.matrix[ROW_4] = init_rows(0.0f, 0.0f, 0.0f, 1.0f);
    return ret;
}

matrix4_4 get_y_rotation_matrix(float theta)
{
    matrix4_4 ret;

    ret.matrix[ROW_1] = init_rows(cos(theta), 0.0f, sin(theta), 0.0f);
    ret.matrix[ROW_2] = init_rows(0.0f, 1.0f, 0.0f, 0.0f);
    ret.matrix[ROW_3] = init_rows(-sin(theta), 0.0f, cos(theta), 0.0f);
    ret.matrix[ROW_4] = init_rows(0.0f, 0.0f, 0.0f, 1.0f);
    return ret;
}


matrix4_4 get_z_rotation_matrix(float theta)
{
    matrix4_4 ret;

    ret.matrix[ROW_1] = init_rows(cos(theta), -sin(theta), 0.0f, 0.0f);
    ret.matrix[ROW_2] = init_rows(sin(theta), cos(theta), 0.0f, 0.0f);
    ret.matrix[ROW_3] = init_rows(0.0f, 0.0f, 1.0f, 0.0f);
    ret.matrix[ROW_4] = init_rows(0.0f, 0.0f, 0.0f, 1.0f);
    return ret;
}

vec3 transform_vector_by_matrix(matrix4_4 m, float vec[3])
{
    vec3 result;
    
    result.cordinat[X] = m.matrix[ROW_1].cordinate[X] * vec[X] +
                         m.matrix[ROW_1].cordinate[Y] * vec[Y] +
                         m.matrix[ROW_1].cordinate[Z] * vec[Z];
    result.cordinat[Y] = m.matrix[ROW_2].cordinate[X] * vec[X] +
                         m.matrix[ROW_2].cordinate[Y] * vec[Y] +
                         m.matrix[ROW_2].cordinate[Z] * vec[Z];
    result.cordinat[Z] = m.matrix[ROW_3].cordinate[X] * vec[X] +
                         m.matrix[ROW_3].cordinate[Y] * vec[Y] +
                         m.matrix[ROW_3].cordinate[Z] * vec[Z];
    return result;
}

float convert_from_degree_to_radian(float degree)
{
    return ((degree * M_PI) / 180.0f);
}

// this function will build a matrix rotation formula around a target axis using Rodrigues algorithm
// target axis will be either forward, up or right for camera status

            // simulation
            //                  y     z
            //                  |   /
            //                  |  /
            //                  | /   
            //     _____________|/______.______x 
            //                  |
            //                  |
            //                  |
            //                  |


matrix4_4 get_axis_rotation_matrix(vec3 axis, float theta)
{
    float c = cosf(theta);
    float s = sinf(theta);
    matrix4_4 ret;

    axis = normalize(axis.cordinat);
    ret.matrix[ROW_1] = init_rows(
                    ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[X])) + c,
                    ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[Y])) - (s * axis.cordinat[Z]),
                    ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[Z])) + (s * axis.cordinat[Y]),
                    0.0f);
    ret.matrix[ROW_2] = init_rows(
                    ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[Y])) + (s * axis.cordinat[Z]),
                    ((1.0f - c) * (axis.cordinat[Y] * axis.cordinat[Y])) + c,
                    ((1.0f - c) * (axis.cordinat[Y] * axis.cordinat[Z])) - (s * axis.cordinat[X]),
                    0.0f);
    ret.matrix[ROW_3] = init_rows(
                    ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[Z])) - (s * axis.cordinat[Y]),
                    ((1.0f - c) * (axis.cordinat[Y] * axis.cordinat[Z])) + (s * axis.cordinat[X]),
                    ((1.0f - c) * (axis.cordinat[Z] * axis.cordinat[Z])) + c,
                    0.0f);
    ret.matrix[ROW_4] = init_rows(0.0f, 0.0f, 0.0f, 1.0f);
    return ret;
}
