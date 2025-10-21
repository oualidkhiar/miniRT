/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Rodrigues_rotation_formula.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 12:06:58 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 17:35:47 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "matrices.h"
// #include "vec3.h"

// // this function will build a matrix rotation formula around a target axis using Rodrigues algorithm
// // target axis will be either forward, up or right

//             // simulation
//             //                  y     z
//             //                  |   /
//             //                  |  /
//             //                  | /   
//             //     _____________|/______.______x 
//             //                  |
//             //                  |
//             //                  |
//             //                  |


// matrix4_4 get_axis_rotation_matrix(vec3 axis, float theta)
// {
//     float c = cosf(theta);
//     float s = sinf(theta);
//     matrix4_4 ret;

//     axis = normalize(axis.cordinat);
//     ret.matrix[ROW_1] = init_rows(
//                     ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[X])) + c,
//                     ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[Y])) - (s * axis.cordinat[Z]),
//                     ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[Z])) + (s * axis.cordinat[Y]),
//                     0.0f);
//     ret.matrix[ROW_2] = init_rows(
//                     ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[Y])) + (s * axis.cordinat[Z]),
//                     ((1.0f - c) * (axis.cordinat[Y] * axis.cordinat[Y])) + c,
//                     ((1.0f - c) * (axis.cordinat[Y] * axis.cordinat[Z])) - (s * axis.cordinat[X]),
//                     0.0f);
//     ret.matrix[ROW_3] = init_rows(
//                     ((1.0f - c) * (axis.cordinat[X] * axis.cordinat[Z])) - (s * axis.cordinat[Y]),
//                     ((1.0f - c) * (axis.cordinat[Y] * axis.cordinat[Z])) + (s * axis.cordinat[X]),
//                     ((1.0f - c) * (axis.cordinat[Z] * axis.cordinat[Z])) + c,
//                     0.0f);
//     ret.matrix[ROW_4] = init_rows(0.0f, 0.0f, 0.0f, 1.0f);
//     return ret;
// }
// // rotate around right vector
// // it means just orientation and up will rotate by an angle around right
// void camera_pitch(t_camera *camera, float angle)
// {
//     matrix4_4 rotation;

//     rotation = get_axis_rotation_matrix(
//         vec3_from_array(camera->right),
//         angle
//     );
//     fill_array(camera->orientation, transform_vector_by_matrix(rotation, camera->orientation).cordinat);
//     fill_array(camera->up, transform_vector_by_matrix(rotation, camera->up).cordinat);
//     fill_array(camera->orientation, normalize(camera->orientation).cordinat);
//     fill_array(camera->up, normalize(camera->up).cordinat);
// }
// // rotate around up vector
// // it means oriantation and right will rotated by an angle around up
// void camera_yaw(t_camera *camera, float angle)
// {
//     matrix4_4 rotation;

//     rotation = get_axis_rotation_matrix(
//         vec3_from_array(camera->up), 
//         angle
//     );
//     fill_array(camera->orientation, transform_vector_by_matrix(rotation, camera->orientation).cordinat);
//     fill_array(camera->right, transform_vector_by_matrix(rotation, camera->right).cordinat);
//     fill_array(camera->orientation, normalize(camera->orientation).cordinat);
//     fill_array(camera->right, normalize(camera->right).cordinat);
// }
// // rotate around forward (orientation)
// // it means right and up will rotated around orientation
// void camera_roll(t_camera *camera, float angle)
// {
//     matrix4_4 rotation;

//     rotation = get_axis_rotation_matrix(
//         vec3_from_array(camera->orientation), 
//         angle
//     );
//     fill_array(camera->right, transform_vector_by_matrix(rotation, camera->right).cordinat);
//     fill_array(camera->up, transform_vector_by_matrix(rotation, camera->up).cordinat);
//     fill_array(camera->right, normalize(camera->right).cordinat);
//     fill_array(camera->up, normalize(camera->up).cordinat);
// }

