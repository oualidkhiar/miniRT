/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_intersection_check.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-17 16:34:29 by Oukhiar           #+#    #+#             */
/*   Updated: 2025-10-17 16:34:29 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

// ray is R(t) = o + Dt;

// cylinder is (P−C)⋅(P−C)−((P−C)⋅A)^2=r^2
// for checkig the finit cylinder ∣(P−C)⋅A∣≤ 2/h​
// p = o + dt === > o - c ==> l so p - c = l + dt
// after calculate this we find  (L⋅L+2t(L⋅D)+t2(D⋅D))−((L⋅A)2+2t(L⋅A)(D⋅A)+t2(D⋅A)2) = r^2
//
//  A = (D⋅D)−(D⋅A)^2
//  B  = 2((L⋅D)−(L⋅A)(D⋅A))
//  c = (L⋅L)−(L⋅A)^2−r^2.

// d ==> riy direction
// l ==> origin ray - cylinder position
// a ==> cylinder axi 
// r ==> cylinder raduis

// the function will calculate this to get the intersection point i there is any sulotion f thise quadratique formula

// calculate normal for cylinder N = normalize((P−C)−(A⋅(P−C))A)

float calculate_a(t_ray ray, t_cylinder *cylinder)
{
    float a;
    float d_dot_a;
    float d_dot_d;

    d_dot_a = dot(ray.direction.cordinat, cylinder->axis);
    d_dot_d = dot(ray.direction.cordinat, ray.direction.cordinat);
    a = d_dot_d - (d_dot_a * d_dot_a);
    return a;
}

float calculate_b(t_ray ray, t_cylinder *cylinder, vec3 l)
{
    float b;
    float l_dot_d;
    float l_dot_a;
    float d_dot_a;

    l_dot_d = dot(l.cordinat, ray.direction.cordinat);
    l_dot_a = dot(l.cordinat, cylinder->axis);
    d_dot_a = dot(ray.direction.cordinat, cylinder->axis);
    b = 2 * (l_dot_d - (l_dot_a * d_dot_a));
    return b;
}

float calculate_c(t_cylinder *cylinder, vec3 l)
{
    float c;
    float l_dot_l;
    float l_dot_a;

    l_dot_l = dot(l.cordinat, l.cordinat);
    l_dot_a = dot(l.cordinat, cylinder->axis);
    c = l_dot_l - (l_dot_a * l_dot_a) - (cylinder->radius * cylinder->radius);
    return c;
}

vec3 calculate_normal(vec3 hit_point, t_cylinder *cylinder)
{
    vec3 normal;
    vec3 tmp_vec_sub;

    tmp_vec_sub = sub_vectors(hit_point.cordinat, cylinder->position);
    normal = normalize(
        sub_vectors(
            tmp_vec_sub.cordinat,
            multi_vector(
                cylinder->axis, 
                dot(
                    tmp_vec_sub.cordinat, cylinder->axis)).cordinat).cordinat
    );
    return normal;
}

hitinfo cylinder_intersect(t_ray ray, t_cylinder *cylinder)
{
    hitinfo ret;
    quadratic_equation continer;
    vec3 l;
    float check_is_outsid;

    ret.did_hit_obj = 0;
    l = sub_vectors(ray.origin.cordinat, cylinder->position);
    continer.a = calculate_a(ray, cylinder);
    continer.b = calculate_b(ray, cylinder, l);
    continer.c = calculate_c(cylinder, l);
    continer.delta = (continer.b * continer.b) 
                    - (4.0f * continer.a * continer.c);
    if (continer.delta < 0.0f)
        return ret;
    continer.delta = sqrtf(continer.delta);
    continer.sol1 = ((-continer.b - continer.delta) / (2 * continer.a));
    continer.sol2 = ((-continer.b + continer.delta) / (2 * continer.a));
    if (continer.sol1 > 0)
        ret.dst = continer.sol1;
    else
        ret.dst = continer.sol2;
    if (ret.dst < 0)
        return ret;
    ret.hit_point = add_vectors(ray.origin.cordinat, 
    multi_vector(ray.direction.cordinat, ret.dst).cordinat);
    check_is_outsid = dot(sub_vectors(ret.hit_point.cordinat, cylinder->position).cordinat, cylinder->axis);
    if (check_is_outsid < 0 || check_is_outsid > cylinder->height)
        return ret;
    ret.did_hit_obj = 1;
    ret.normal = calculate_normal(ret.hit_point, cylinder);
    return ret;
}

// I should check the intersect with caps of cylinder