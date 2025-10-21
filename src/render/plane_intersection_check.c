/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane_intersection_check.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-18 09:20:03 by Oukhiar           #+#    #+#             */
/*   Updated: 2025-10-18 09:20:03 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

// plane is defind by P0 AND Normal vector n (perpendicular to the plane)
// if (p - p0).n = 0

// ray is R(t) = o + Dt ==> o start ray D direction of ray t time or scalare

// itersection check will be 
// (o + Dt - p0).n = 0 ==>
// (o - p0).n + (Dt).n = 0
// (Dt).n = (p0 - o).n
// t  = (p0 - o).n
//      ------------
//          D.n

// if ray intersect with the plane that means the dot 

hitinfo plane_intersect(t_ray ray, t_plane *plane)
{
    hitinfo ret;
    vec3 p_mines_o;
    float d_dot_normal;
    float t;

    ret.did_hit_obj = 0;
    d_dot_normal = dot(ray.direction.cordinat, plane->normal);
    if (d_dot_normal == 0)
        return ret;
    p_mines_o = sub_vectors(plane->point, ray.origin.cordinat);
    t = dot(p_mines_o.cordinat, plane->normal) / d_dot_normal;
    if (t > 0)
    {
        ret.did_hit_obj = 1;
        ret.hit_point = add_vectors(ray.origin.cordinat, 
        multi_vector(ray.direction.cordinat, t).cordinat);
        ret.dst = t;
        fill_array(ret.normal.cordinat, plane->normal);
        return ret;
    }
    return ret;
}