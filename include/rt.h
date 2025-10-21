/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rt.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 11:41:38 by hboutale          #+#    #+#             */
/*   Updated: 2025/10/15 13:53:52 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RT_H
#define RT_H
#include "libft.h"

typedef enum e_object_type
{
    SPHERE,
    PLANE,
    CYLINDER,
    CAMEARA,
    LIGHT,
    AMBIENT
} t_object_type;

typedef struct s_object
{
    t_object_type type;
    void *data;
} t_object;

typedef struct 
{
    float r;
    float g;
    float b;
    float intensity;
} t_color;

typedef struct s_sphere
{
    float radius;
    float position[3];
    t_color color;
} t_sphere;

typedef struct s_plane
{
    float normal[3];
    float point[3];
    t_color color;
} t_plane;

typedef struct s_cylinder
{
    float radius;
    float height;
    float position[3];
    float axis[3];
    t_color color;
} t_cylinder;

typedef struct s_camera
{
    float position[3];
    float orientation[3];
    float right[3];
    float up[3];
    float fov;
} t_camera;

typedef struct s_light
{
    float position[3];
    float intensity;
    t_color color;
} t_light;

typedef struct s_ambient
{
    float intensity;
    t_color color;
} t_ambient;

typedef struct s_scene
{
    t_list *objects;
    t_camera *camera;
    t_light *light;
    t_ambient *ambient;
} t_scene;

#endif
