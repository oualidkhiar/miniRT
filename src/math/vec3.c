/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec3.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 13:27:26 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/14 17:37:42 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vec3.h"

float dot(float vec1[VECSIZE], float vec2[VECSIZE])
{
    return ((vec1[X] * vec2[X]) + 
            (vec1[Y] * vec2[Y]) + 
            (vec1[Z] * vec2[Z]));
}

vec3 add_vectors(float vec1[VECSIZE], float vec2[VECSIZE])
{
    vec3 ret;

    ret.cordinat[X] = (vec1[X] + vec2[X]);
    ret.cordinat[Y] = (vec1[Y] + vec2[Y]);
    ret.cordinat[Z] = (vec1[Z] + vec2[Z]);
    return ret;
}

vec3 sub_vectors(float vec1[VECSIZE], float vec2[VECSIZE])
{
    vec3 ret;

    ret.cordinat[X] = (vec1[X] - vec2[X]);
    ret.cordinat[Y] = (vec1[Y] - vec2[Y]);
    ret.cordinat[Z] = (vec1[Z] - vec2[Z]);
    return ret;
}

float vector_length(float vec[VECSIZE])
{
    return sqrtf(dot(vec, vec));
}

vec3 normalize(float vec[VECSIZE])
{
    vec3 ret;
    float magnitude;

    magnitude = vector_length(vec);
    ret.cordinat[X] = (vec[X] / magnitude);
    ret.cordinat[Y] = (vec[Y] / magnitude);
    ret.cordinat[Z] = (vec[Z] / magnitude);
    return ret;
}

vec3 multi_vector(float vec1[VECSIZE], float value)
{
    vec3 ret;

    ret.cordinat[X] = (vec1[X] * value);
    ret.cordinat[Y] = (vec1[Y] * value);
    ret.cordinat[Z] = (vec1[Z] * value);
    return ret;
}

vec3 cross(float a[3], float b[3])
{
    vec3 r;
    r.cordinat[X] = a[Y] * b[Z] - a[Z] * b[Y];
    r.cordinat[Y] = a[Z] * b[X] - a[X] * b[Z];
    r.cordinat[Z] = a[X] * b[Y] - a[Y] * b[X];
    return r;
}

vec3 vec_scale(float a[3], float s) 
{
    return (vec3){a[X] * s, a[Y] * s, a[Z] * s};
}
// to reduce the initialization of arrays from vec3
void fill_array(float dest[3], float src[3])
{
    dest[X] = src[X];
    dest[Y] = src[Y];
    dest[Z] = src[Z];   
} 

vec3 vec3_from_array(float arr[3])
{
    vec3 v;

    v.cordinat[X] = arr[X];
    v.cordinat[Y] = arr[Y];
    v.cordinat[Z] = arr[Z];
    return v;
}
