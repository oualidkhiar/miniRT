/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_key_press.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-15 17:42:33 by Oukhiar           #+#    #+#             */
/*   Updated: 2025-10-15 17:42:33 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "event.h"

int for_camera(int key)
{
    if (
        key == C_ROTATERIGHT || 
        key == C_ROTATELEFT || 
        key == C_ROTATEUP || 
        key == C_ROTATEDOWN || 
        key == C_ROTATECLOCkWISE || 
        key == C_ROTATECOUNTERCLOCKWISE ||
        key == C_TRANSLATEFORWARD ||
        key == C_TRANSLATEBACKWARD ||
        key == C_TRANSLATERIGHT ||
        key == C_TRANSLATELEFT ||
        key == C_TRANSLATEUP || 
        key == C_TRANSLATEDOWN
    )
    {
        return TRUE;
    }
    return FALSE;
}

int for_light(int key)
{
    if (
        key == L_ROTATELEFTAROUNDZAXI ||
        key == L_ROTATERIGHTAROUNDZAXI ||
        key == L_ROTATELEFTAROUNDXAXI ||
        key == L_ROTATERIGHTAROUNDXAXI ||
        key == L_ROTATELEFTAROUNDYAXI ||
        key == L_ROTATERIGHTAROUNDYAXI || 
        key == L_TRANSLATEBACKWARDZAXI ||
        key == L_TRANSLATEFORWARDZAXI ||
        key == L_TRANSLATEBACKWARDXAXI ||
        key == L_TRANSLATEFORWARDXAXI ||
        key == L_TRANSLATEBACKWARDYAXI ||
        key == L_TRANSLATEFORWARDYAXI
    )
    {
        return TRUE;
    }
    return FALSE;
}

int for_object(int key)
{
    if (
        key == O_ROTATELEFTAROUNDZAXI ||
        key == O_ROTATERIGHTAROUNDZAXI ||
        key == O_ROTATELEFTAROUNDXAXI ||
        key == O_ROTATERIGHTAROUNDXAXI ||
        key == O_ROTATELEFTAROUNDYAXI ||
        key == O_ROTATERIGHTAROUNDYAXI || 
        key == O_TRANSLATEBACKWARDZAXI ||
        key == O_TRANSLATEFORWARDZAXI ||
        key == O_TRANSLATEBACKWARDXAXI ||
        key == O_TRANSLATEFORWARDXAXI ||
        key == O_TRANSLATEBACKWARDYAXI ||
        key == O_TRANSLATEFORWARDYAXI
    )
    {
        return TRUE;
    }
    return FALSE;
}

int check_key_press(int key, void *param)
{
    t_render *render;
    printf("%d\n", key);

    render = (t_render *)param;
    if (for_camera(key))
        get_target_camera_motion(key, render);
    else if (for_light(key))
        get_target_light_motion(key ,render);
    // else if (for_object(key) && ((t_object *)(render->scene->objects)->content)->type != SPHERE) // implement the intersect with other object first and then move to complet this part
    //     get_target_object_motion(key, render);
    return 0;
}