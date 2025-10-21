/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 18:07:09 by Oukhiar           #+#    #+#             */
/*   Updated: 2025/10/15 18:14:09 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EVENT_H
#define EVENT_H

#include "../render/render.h"

// motions factor
#define THETA_FACTOR 0.261799 // 15 degree
#define TRANSLATE_FACTOR 0.4f
//

#define C_ROTATERIGHT 65363     // shares 
#define C_ROTATELEFT 65361  // shares 
#define C_ROTATEUP 65362    // shares
#define C_ROTATEDOWN 65364  // shares
#define C_ROTATECLOCkWISE 46 // >
#define C_ROTATECOUNTERCLOCKWISE 44 // <
#define C_TRANSLATEFORWARD 98 // move forward by pressing key 'B'
#define C_TRANSLATEBACKWARD 110 // move backward by pressing key 'N'
#define C_TRANSLATERIGHT 120 // move right by pressing key 'X'
#define C_TRANSLATELEFT 122 // move left by pressing key 'Z'
#define C_TRANSLATEUP 99 // move up by pressing key 'C'
#define C_TRANSLATEDOWN 118 // move down by pressing key 'V'

#define L_ROTATELEFTAROUNDZAXI 97 // LEFT rotation of light around Z axi by pressing KEY 'A' 
#define L_ROTATERIGHTAROUNDZAXI 115 // RIGHT rotation of light around Z axi by pressing KEY 'S'
#define L_ROTATELEFTAROUNDXAXI 100 // LEFT ROTATION OF LIGHT AROUND X AXI BY pressing key 'D'
#define L_ROTATERIGHTAROUNDXAXI 102 // right rotation of light around x axi by pressing key 'F'
#define L_ROTATELEFTAROUNDYAXI 103 // LEFT rotation of light around y axi by presiing key 'G'
#define L_ROTATERIGHTAROUNDYAXI 104 // right rotation of light around y axi by pressing key 'H'
#define L_TRANSLATEBACKWARDZAXI 106 // LEFT rotation of light around Z axi by pressing KEY 'A' 
#define L_TRANSLATEFORWARDZAXI 107 // RIGHT rotation of light around Z axi by pressing KEY 'S'
#define L_TRANSLATEBACKWARDXAXI 108 // LEFT ROTATION OF LIGHT AROUND X AXI BY pressing key 'D'
#define L_TRANSLATEFORWARDXAXI 59 // right rotation of light around x axi by pressing key 'F'
#define L_TRANSLATEBACKWARDYAXI 39 // LEFT rotation of light around y axi by presiing key 'G'
#define L_TRANSLATEFORWARDYAXI 65293 // right rotation of light around y axi by pressing key 'H'


#define O_ROTATELEFTAROUNDZAXI 113  // LEFT rotation of object around Z axi by pressing KEY 'Q'
#define O_ROTATERIGHTAROUNDZAXI 119 // RIGHT rotation of object around Z axi by pressing KEY 'W'
#define O_ROTATELEFTAROUNDXAXI 101 // LEFT ROTATION OF object AROUND X AXI BY pressing key 'E'
#define O_ROTATERIGHTAROUNDXAXI 114 // right rotation of object around x axi by pressing key 'R'
#define O_ROTATELEFTAROUNDYAXI 116 // LEFT rotation of object around y axi by presiing key 'T'
#define O_ROTATERIGHTAROUNDYAXI 121 // right rotation of object around y axi by pressing key 'Y'
#define O_TRANSLATEBACKWARDZAXI 117 // LEFT rotation of object around Z axi by pressing KEY 'U'
#define O_TRANSLATEFORWARDZAXI 105 // RIGHT rotation of object around Z axi by pressing KEY 'I'
#define O_TRANSLATEBACKWARDXAXI 111 // LEFT ROTATION OF object AROUND X AXI BY pressing key 'O'
#define O_TRANSLATEFORWARDXAXI 112 // right rotation of object around x axi by pressing key 'P'
#define O_TRANSLATEBACKWARDYAXI 91 // LEFT rotation of object around y axi by presiing key '['
#define O_TRANSLATEFORWARDYAXI 93 // right rotation of object around y axi by pressing key ']'
// extruct key
int check_key_press(int key, void *param);

// camera translation and rotation ---------------------------
void get_target_camera_motion(int button, t_render *render);
void camera_pitch(t_camera *camera, float angle);
void camera_yaw(t_camera *camera, float angle);
void camera_roll(t_camera *camera, float angle);
void camera_translate_forward_backward(t_camera *camera, float scale_factor, char type);
void camera_translate_left_right(t_camera *camera, float scale_factor, char type);
void camera_translate_up_down(t_camera *camera, float scale_factor, char type);
// ------------------------------------------
// light translation and rotation
void get_target_light_motion(int key, t_render *render);
void light_yaw(float light_pos[3], float angle);
void light_pitch(float light_pos[3], float angle);
void light_roll(float light_pos[3], float angle);
void translate_to_target_axis(float pos[3], float scale_factor, int axi);
//
// object translation and rotation

//
// zoom in out
int check_zoom_type(int mouse_movement, int x, int y, void *param);
void zoom_out(t_render *render, int mouse_x, int mouse_y);
void zoom_in(t_render *render, int mouse_x, int mouse_y);
// ------------------------------------------------
#endif