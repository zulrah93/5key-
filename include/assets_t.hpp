#ifndef ASSETS_T_HPP
#define ASSETS_T_HPP

#include <raylib.h>
#include <vector>

struct assets_t {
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
    std::vector<Sound>  note_sounds;
};

#endif