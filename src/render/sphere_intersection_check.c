/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere_intersection_check.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 20:42:18 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/14 20:42:44 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

// intersection sphere equation is 
// (p - c)^2 = r^2 ==> P(t) = o + td; ==> (td + o - c)^2 = r^2 ==> let us replace o - c by l 
// to clean the calcule so we will find
// (td + l)^2 = r^2 ==> (td)^2 + 2*(dl)t + l^2 = r^2 ==> (d.d)t^2 + (2.d.l)t + (l.l - r.r) = 0 the variable t is the dst that we are searching for
// now it looks (AX^2 + BX + C = 0)
// than we have to calculate the discreminant delta if there is a sulotion 
// so it is the intersect point if not the line not intersect the sphere

// radius = length of vector (hitpoint - center) so we can use anyone 
// i dont normalize the vector ret.normal cause it is already normalized when we 
// devide by radius and radius as we said is the length of the vector

hitinfo sphere_intersect(t_ray ray, t_sphere *sphere)
{
    hitinfo ret = {0};
    quadratic_equation continer;
    vec3 oc;

    oc = sub_vectors(ray.origin.cordinat, sphere->position);
    continer.a = dot(ray.direction.cordinat, ray.direction.cordinat);
    continer.b = 2 * dot(ray.direction.cordinat, oc.cordinat);
    continer.c = dot(oc.cordinat, oc.cordinat) - (sphere->radius * sphere->radius);
    continer.delta = (continer.b * continer.b) - (4 * continer.a * continer.c);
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
    ret.did_hit_obj = 1;
    ret.hit_point = add_vectors(ray.origin.cordinat, multi_vector(ray.direction.cordinat, ret.dst).cordinat);
    ret.normal = multi_vector(sub_vectors(ret.hit_point.cordinat, sphere->position).cordinat, (1.0f/sphere->radius));
    return ret;
}
