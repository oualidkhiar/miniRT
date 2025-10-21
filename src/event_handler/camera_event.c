/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_event.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 20:00:58 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 17:36:07 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "event.h"

void get_target_camera_motion(int key, t_render *render)
{
    if (key == C_ROTATERIGHT)
        camera_yaw(render->scene->camera, -THETA_FACTOR);
    else if (key == C_ROTATELEFT)
        camera_yaw(render->scene->camera, THETA_FACTOR);
    else if (key == C_ROTATEUP)
        camera_pitch(render->scene->camera, THETA_FACTOR);
    else if (key == C_ROTATEDOWN)
        camera_pitch(render->scene->camera, -THETA_FACTOR);
    else if (key == C_ROTATECLOCkWISE)
        camera_roll(render->scene->camera, THETA_FACTOR);
    else if (key == C_ROTATECOUNTERCLOCKWISE)
        camera_roll(render->scene->camera, -THETA_FACTOR);
    else if (key == C_TRANSLATEFORWARD)
        camera_translate_forward_backward(render->scene->camera, TRANSLATE_FACTOR, 'F');
    else if (key == C_TRANSLATEBACKWARD)
        camera_translate_forward_backward(render->scene->camera, TRANSLATE_FACTOR, 'B');
    else if (key == C_TRANSLATERIGHT)
        camera_translate_left_right(render->scene->camera, TRANSLATE_FACTOR, 'R');
    else if (key == C_TRANSLATELEFT)
        camera_translate_left_right(render->scene->camera, TRANSLATE_FACTOR, 'L');
    else if (key == C_TRANSLATEUP)
        camera_translate_up_down(render->scene->camera, TRANSLATE_FACTOR, 'U');
    else if (key == C_TRANSLATEDOWN)
        camera_translate_up_down(render->scene->camera, TRANSLATE_FACTOR, 'D');
    StartDrawing(render);
    draw(render->canvas);
}
