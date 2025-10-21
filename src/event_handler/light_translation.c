/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light_translation.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-16 16:42:15 by Oukhiar           #+#    #+#             */
/*   Updated: 2025-10-16 16:42:15 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "event.h"

void translate_to_target_axis(float pos[3], float scale_factor, int axi)
{
    float speed;

    speed = 4.0f;
    pos[axi] += scale_factor * speed;
}