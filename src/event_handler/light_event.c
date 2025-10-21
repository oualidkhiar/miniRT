/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light_event.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-16 13:24:13 by Oukhiar           #+#    #+#             */
/*   Updated: 2025-10-16 13:24:13 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "event.h"

void get_target_light_motion(int key, t_render *render)
{
    if (key == L_ROTATELEFTAROUNDZAXI)
        light_yaw(render->scene->light->position, -THETA_FACTOR); // left rotation around Z axi
    else if (key == L_ROTATERIGHTAROUNDZAXI)
        light_yaw(render->scene->light->position, THETA_FACTOR); // right rotation around Z axi
    else if (key == L_ROTATELEFTAROUNDXAXI)
        light_roll(render->scene->light->position, -THETA_FACTOR); // left rotation around x axi
    else if (key == L_ROTATERIGHTAROUNDXAXI)
        light_roll(render->scene->light->position, THETA_FACTOR); // right rotation around x axi
    else if (key == L_ROTATELEFTAROUNDYAXI)
        light_pitch(render->scene->light->position, -THETA_FACTOR); // left rotation around y axi
    else if (key == L_ROTATERIGHTAROUNDYAXI)
        light_pitch(render->scene->light->position, THETA_FACTOR); // right rotation around y axi
    else if (key == L_TRANSLATEBACKWARDZAXI)
        translate_to_target_axis(render->scene->light->position, -TRANSLATE_FACTOR, Z);
    else if (key == L_TRANSLATEFORWARDZAXI)
        translate_to_target_axis(render->scene->light->position, TRANSLATE_FACTOR, Z);
    else if (key == L_TRANSLATEBACKWARDXAXI)
        translate_to_target_axis(render->scene->light->position, -TRANSLATE_FACTOR, X);
    else if (key == L_TRANSLATEFORWARDXAXI)
        translate_to_target_axis(render->scene->light->position, TRANSLATE_FACTOR, X);
    else if (key == L_TRANSLATEBACKWARDYAXI)
        translate_to_target_axis(render->scene->light->position, -TRANSLATE_FACTOR, Y);
    else if (key == L_TRANSLATEFORWARDYAXI)
        translate_to_target_axis(render->scene->light->position, TRANSLATE_FACTOR, Y);
    StartDrawing(render);
    draw(render->canvas);
}