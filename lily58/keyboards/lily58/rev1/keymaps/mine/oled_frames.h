#pragma once

#define OLED_FRAME_SIZE 512
#define RIGHT_OLED_ANIMATION_FRAMES_COUNT 8

extern const char base_layer[OLED_FRAME_SIZE];
extern const char low_layer[OLED_FRAME_SIZE];
extern const char high_layer[OLED_FRAME_SIZE];
extern const char adj_layer[OLED_FRAME_SIZE];

extern const char *const
    right_oled_animation_frames[RIGHT_OLED_ANIMATION_FRAMES_COUNT];
