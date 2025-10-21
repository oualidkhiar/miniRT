/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec3.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 13:53:03 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/14 20:20:31 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VEC3_H
#define VEC3_H

#include <math.h>

#define X 0
#define Y 1
#define Z 2
#define VECSIZE 3

typedef struct
{
    float cordinat[VECSIZE];
} vec3;

float dot(float vec1[VECSIZE], float vec2[VECSIZE]);
float vector_length(float vec[VECSIZE]);
void fill_array(float dest[3], float src[3]);
vec3 add_vectors(float vec1[VECSIZE], float vec2[VECSIZE]);
vec3 sub_vectors(float vec1[VECSIZE], float vec2[VECSIZE]);
vec3 normalize(float vec[VECSIZE]);
vec3 multi_vector(float vec1[VECSIZE], float value);
vec3 vec_scale(float a[3], float s);
vec3 cross(float a[3], float b[3]);
vec3 vec3_from_array(float arr[3]);

#endif