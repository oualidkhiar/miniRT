/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 20:04:28 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 18:02:55 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
#define RENDER_H

#include "../math/vec3.h"
#include "../math/matrices.h"
#include "../../include/utils.h"
#include "../../include/canvas.h"
#include "../../include/constants.h"
#include "../../include/parse.h"
#include "../math/math_utils.h"

typedef struct 
{
    int did_hit_obj;
    float dst;
    vec3 hit_point;
    vec3 normal;
}   hitinfo;

typedef struct s_ray 
{
    vec3 direction;
    vec3 origin;
}   t_ray;

typedef struct 
{
    float x_view_port;
    float y_view_port;
}   camera_view;


typedef struct
{
    t_canvas *canvas;
    t_scene *scene;
    t_ray   ray;
    hitinfo ray_info;
    t_color color;
    camera_view view;
} t_render;


// ray info
vec3 get_ray_direction(t_render *render);
void init_start_ray_position_x_y(t_ray *ray, t_camera *camera, int *x, int *y);

//color manager
int clamp_to_rgb(float r, float g, float b);
int clamp(int value, int min, int max);
t_color get_color_background(t_ambient *ambient);
t_color get_color_intersection(t_scene *scene, float intensity, t_object *clossest_obj);
//object intersect
hitinfo sphere_intersect(t_ray ray, t_sphere *sphere);
hitinfo plane_intersect(t_ray ray, t_plane *plane);
hitinfo cylinder_intersect(t_ray ray, t_cylinder *cylinder);

// camera needed
float mapintovewPort(float fov, int cord, char type);
void get_all_orientations_for_camera(t_camera *camera);
// render function
void StartDrawing(t_render *render);

#endif