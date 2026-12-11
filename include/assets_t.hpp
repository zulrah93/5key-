#ifndef ASSETS_T_HPP
#define ASSETS_T_HPP

#include <raylib.h>

struct assets_t {
    bool synth_assets_loaded;
    Font font;
    Texture2D center_arrow_texture;
    Texture2D left_up_arrow_texture;
    Texture2D right_up_arrow_texture;
    Texture2D left_down_arrow_texture;
    Texture2D right_down_arrow_texture;
    Texture2D center_arrow_rec_texture;
    Texture2D left_up_arrow_rec_texture;
    Texture2D right_up_arrow_rec_texture;
    Texture2D left_down_arrow_rec_texture;
    Texture2D right_down_arrow_rec_texture;
    Sound clap_assist_audio;
    Sound  note_sounds[128]; // Index equivalent of midi note id
    float* note_samples[128]; // Index equivalent of midi note id
};

#endif