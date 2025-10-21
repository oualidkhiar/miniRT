/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrices.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 20:19:22 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 18:02:11 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MATRICES_H
#define MATRICES_H

#include "vec3.h"
#include <math.h>
#include <stdbool.h>
#include "math_utils.h"
// #define M_PI 3.14159265358979323846

#define SCALE_UP_FACTOR 0.9f
#define SCALE_DOWN_FACTOR 1.12f
#define VECTOR_SIZE 4
#define MATRIX_SIZE 4
#define X_CORDINATE 0
#define Y_CORDINATE 1
#define Z_CORDINATE 2
#define HOMOGENEOUS_CORDINATE 3
#define ROW_1 0
#define ROW_2 1
#define ROW_3 2
#define ROW_4 3
#define ZOOM_FACTOR 1.2f


typedef struct
{
    float cordinate[VECTOR_SIZE];
}   vector4;

typedef struct
{
    vector4 matrix[MATRIX_SIZE];
}   matrix4_4;


// for object transformation--------------------
vector4     init_rows(float x, float y, float z, float w);
matrix4_4   get_translation_matrix(float tx, float ty, float tz);
matrix4_4   get_y_rotation_matrix(float theta);
matrix4_4   get_z_rotation_matrix(float theta);
matrix4_4   get_x_rotation_matrix(float theta);
matrix4_4   get_axis_rotation_matrix(vec3 axis, float theta);
vec3        transform_vector_by_matrix(matrix4_4 m, float vec[3]);
float       convert_from_degree_to_radian(float fov);
// for camera rotation--------------------------------
// matrix4_4 get_axis_rotation_matrix(vec3 axis, float theta);
// vec3 vec3_from_array(float arr[3]);
// vec3 transform_vector_by_matrix(matrix4_4 m, float vec[3]);
// void camera_pitch(t_camera *camera, float angle);
// void camera_yaw(t_camera *camera, float angle);
// void camera_roll(t_camera *camera, float angle);
//-----------------------------
#endif