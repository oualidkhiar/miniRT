/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_translation.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-15 20:02:59 by Oukhiar           #+#    #+#             */
/*   Updated: 2025-10-15 20:02:59 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "event.h"

void camera_translate_forward_backward(t_camera *camera, float scale_factor, char type)
{
    if (type == 'F')
        fill_array(
        camera->position, 
        add_vectors(
        camera->position, 
        multi_vector(
        camera->orientation, 
        scale_factor).cordinat
    ).cordinat
    );
    else if (type == 'B')
        fill_array(
        camera->position, 
        sub_vectors(
        camera->position, 
        multi_vector(
        camera->orientation, 
        scale_factor).cordinat
    ).cordinat
    );
}

void camera_translate_left_right(t_camera *camera, float scale_factor, char type)
{
    if (type == 'R')
        fill_array(
        camera->position, 
        add_vectors(
        camera->position, 
        multi_vector(
        camera->right, 
        scale_factor).cordinat
    ).cordinat
    );
    else if (type == 'L')
        fill_array(
        camera->position, 
        sub_vectors(
        camera->position, 
        multi_vector(
        camera->right, 
        scale_factor).cordinat
    ).cordinat
    );
}

void camera_translate_up_down(t_camera *camera, float scale_factor, char type)
{
    if (type == 'U')
        fill_array(
        camera->position, 
        add_vectors(
        camera->position, 
        multi_vector(
        camera->up, 
        scale_factor).cordinat
    ).cordinat
    );
    else if (type == 'D')
        fill_array(
        camera->position,
        sub_vectors(
        camera->position, 
        multi_vector(
        camera->up,
        scale_factor).cordinat
    ).cordinat
    );
}