#ifndef TIMING_METADATA_HPP
#define TIMING_METADATA_HPP

#include <raylib.h>
#include <chrono>
#include <cstdint>

struct timing_metadata_t {
    std::chrono::time_point<std::chrono::steady_clock> frame_delta_ms;
    uint16_t ms_since_last_frame;
    uint16_t current_frame_count_ms;
    uint16_t current_frame_count_ms_measure_line;
    int16_t on_beat;
    int16_t osc_draw_frames_left;
    int16_t left_up_draw_frames_left;
    int16_t right_up_draw_frames_left;
    int16_t center_draw_frames_left;
    int16_t left_down_draw_frames_left;
    int16_t right_down_draw_frames_left;
    double bpm;
    double bpm_test_resolution;
    Vector2 measure_line_start;
    Vector2 measure_line_end;
    uint16_t current_32nd_tick;
};

#endif