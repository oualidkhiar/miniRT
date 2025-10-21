/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math_utils.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 20:36:15 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 18:00:31 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <math.h>

#define M_PI 3.14159265358979323846


typedef struct
{
    float a;
    float b;
    float c;
    float delta;
    float sol1;
    float sol2;
}   quadratic_equation;


// float       convert_from_degree_to_radian(float fov);

#endif