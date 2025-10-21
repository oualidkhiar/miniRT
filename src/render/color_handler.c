/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 20:32:42 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 13:41:23 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"


// this genrate the collor for the pixel if it intersect with the object and 
// the angle between normal and light direction less than 90 and bigger then 0 the color 
// will be the color of the object multiply by intensity (deppand on the angle)
// otherwise the color will be just just the ambient light color like the other surface for simulate the shadow

t_color get_object_color(t_object *obj)
{
    if (obj->type == SPHERE)
        return (((t_sphere *)(obj->data))->color);
    else if (obj->type == PLANE)
        return (((t_plane *)(obj->data))->color);
    else
        return (((t_cylinder *)(obj->data))->color);
}

t_color get_color_intersection(t_scene *scene, float intensity, t_object *clossest_obj)
{
    t_color ret;
    t_ambient *ambient;
    t_light *light;
    t_color obj_color;

    obj_color = get_object_color(clossest_obj);
    ambient = scene->ambient;
    light = scene->light;
    ret.r = obj_color.r * (ambient->intensity * 
                                ambient->color.r + 
                                light->intensity * 
                                light->color.r * 
                                intensity);
    ret.g = obj_color.g * (ambient->intensity * 
                                ambient->color.g + 
                                light->intensity * 
                                light->color.g * 
                                intensity);
    ret.b = obj_color.b * (ambient->intensity * 
                                ambient->color.b + 
                                light->intensity * 
                                light->color.b * 
                                intensity);
    return ret;
}

t_color get_color_background(t_ambient *ambient)
{
    t_color ret;

    ret.r = ambient->color.r * ambient->intensity;
    ret.g = ambient->color.g * ambient->intensity;
    ret.b = ambient->color.b * ambient->intensity;
    return ret;
}

int clamp(int value, int min, int max)
{
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

int clamp_to_rgb(float r, float g, float b)
{
    int R = clamp((int)r, 0, 255);
    int G = clamp((int)g, 0, 255);
    int B = clamp((int)b, 0, 255);
    return (R << 16) | (G << 8) | B;
}
