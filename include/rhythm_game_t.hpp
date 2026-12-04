#ifndef GAME_HPP
#define GAME_HPP

#include <assets_t.hpp>
#include <chrono>
#include <iostream>

//1408 x 881
static constexpr size_t SCREEN_WIDTH{1408};
static constexpr size_t SCREEN_HEIGHT{881};
static constexpr size_t TARGET_FRAMERATE{60};
static constexpr size_t LARGE_TEXT_FONT{80};
static constexpr size_t MEDIUM_TEXT_FONT{40};
static constexpr size_t REGULAR_TEXT_FONT{16};
static constexpr size_t MENU_X_POSITION{(SCREEN_WIDTH/3) + 128};
static constexpr size_t MENU_Y_TITLE_POSITION{40};

enum game_state_t : uint8_t {
    menu = 0,
    song_selection = 2,
    playing = 2,
    scoring_screen = 3
};

enum menu_options_t : uint8_t {
    start_song_selection = 0,
    exit_game = 1
};

class rhythm_game_t {
public:
    rhythm_game_t() : m_game_state{game_state_t::menu}, m_current_selected_option{menu_options_t::start_song_selection},
                                                                                m_key_down{false}, m_current_frame_count_ms{}, m_on_beat{0} {
        m_assets.font = LoadFont("assets/GohuFontuni14NerdFont-Regular.ttf");
        // Arrows
        m_assets.center_arrow_texture = LoadTexture("assets/center.png");
        m_assets.left_down_arrow_texture = LoadTexture("assets/left_down.png");
        m_assets.right_down_arrow_texture = LoadTexture("assets/right_down.png");
        m_assets.left_up_arrow_texture = LoadTexture("assets/left_up.png");
        m_assets.right_up_arrow_texture = LoadTexture("assets/right_up.png");
        // Receptacles
        m_assets.center_arrow_rec_texture = LoadTexture("assets/center_receptacle.png");
        m_assets.left_down_arrow_rec_texture = LoadTexture("assets/left_down_receptacle.png");
        m_assets.right_down_arrow_rec_texture = LoadTexture("assets/right_down_receptacle.png");
        m_assets.left_up_arrow_rec_texture = LoadTexture("assets/left_up_receptacle.png");
        m_assets.right_up_arrow_rec_texture = LoadTexture("assets/right_up_receptacle.png");
        //Load Audio
        InitAudioDevice();
        m_assets.clap_assist_audio = LoadSound("assets/GameplayAssist clap.ogg");
        m_frame_delta_ms = std::chrono::steady_clock::now();
    }

    ~rhythm_game_t() {
        UnloadSound(m_assets.clap_assist_audio);
        CloseAudioDevice();
    }

    void on_update() {
        switch (m_game_state) {
            case game_state_t::menu: {
                if (!m_key_down && IsKeyDown(KEY_UP)) {
                    m_current_selected_option++;
                    if  (m_current_selected_option >= 2) {
                        m_current_selected_option = menu_options_t::start_song_selection;
                    }
                    m_key_down = true;
                }
                else if (!m_key_down && IsKeyDown(KEY_DOWN)) {
                    if (m_current_selected_option == menu_options_t::start_song_selection) {
                        m_current_selected_option = menu_options_t::exit_game;
                    }
                    else {
                        m_current_selected_option--;
                    }
                    m_key_down = true;
                }

                if (IsKeyPressed(KEY_ENTER)) {
                    switch (m_current_selected_option) {
                        case menu_options_t::start_song_selection: {
                            m_game_state = game_state_t::playing;
                            break;
                        }
                        case menu_options_t::exit_game: {
                            CloseWindow();
                            break;
                        }
                    }
                }

                if (IsKeyUp(KEY_DOWN) && IsKeyUp(KEY_UP)) {
                    m_key_down = false;
                }
                break;
            }
            case game_state_t::playing: {

                break;
            }
            default: {
                break;
            }
        }
    }
    void on_render() {
        uint16_t ms_since_last_frame = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - m_frame_delta_ms).count();
        m_frame_delta_ms = std::chrono::steady_clock::now();
        m_current_frame_count_ms += ms_since_last_frame;
        DrawFPS(0, 0);
        switch (m_game_state) {
            case game_state_t::menu: {

                //Draw menu
                DrawTextEx(m_assets.font, "5key++", {MENU_X_POSITION, MENU_Y_TITLE_POSITION}, LARGE_TEXT_FONT, 0.0, PURPLE);
                DrawTextEx(m_assets.font, "Start Song Selection",
                            {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 250},
                            MEDIUM_TEXT_FONT, 0.0, (m_current_selected_option == menu_options_t::start_song_selection) ? DARKBLUE : BLACK);
                DrawTextEx(m_assets.font, "Exit", {MENU_X_POSITION + 80, MENU_Y_TITLE_POSITION + 300 + 40},
                            MEDIUM_TEXT_FONT, 0.0, (m_current_selected_option == menu_options_t::exit_game) ? DARKBLUE : BLACK);

                //Draw arrows for visual appeal
                DrawTexture(m_assets.left_up_arrow_texture, 10, 50, WHITE);
                DrawTexture(m_assets.right_up_arrow_texture, SCREEN_WIDTH - 100, 50, WHITE);
                DrawTexture(m_assets.left_down_arrow_texture, 10,  SCREEN_HEIGHT - 200, WHITE);
                DrawTexture(m_assets.right_down_arrow_texture, SCREEN_WIDTH - 100, SCREEN_HEIGHT - 200, WHITE);
                break;
            }
            case game_state_t::playing: {
                DrawTexture(m_assets.left_down_arrow_rec_texture, SCREEN_WIDTH / 3, 50, WHITE);
                DrawTexture(m_assets.left_up_arrow_rec_texture, (SCREEN_WIDTH / 3) + 100, 50, WHITE);
                DrawTexture(m_assets.center_arrow_rec_texture, (SCREEN_WIDTH / 3) +  180, 50, WHITE);
                DrawTexture(m_assets.right_down_arrow_rec_texture, (SCREEN_WIDTH / 3) +  260,  50, WHITE);
                DrawTexture(m_assets.right_up_arrow_rec_texture, (SCREEN_WIDTH / 3) +  340, 50, WHITE);

                if (m_on_beat >= 0) {
                    DrawTexture(m_assets.center_arrow_rec_texture, (SCREEN_WIDTH / 3) + 180, (SCREEN_HEIGHT / 2) - 80, WHITE);
                    m_on_beat--;
                }


                const double TEST_BPM{80};
                DrawTextEx(m_assets.font, std::format("BPM: {}", TEST_BPM).c_str(), { (SCREEN_WIDTH / 3) + 90,  (SCREEN_HEIGHT / 2) + 80}, MEDIUM_TEXT_FONT, 0.0, BLACK);
                if (m_current_frame_count_ms >= static_cast<uint16_t>(1000.0 * (static_cast<double>(TARGET_FRAMERATE) / TEST_BPM))) {
                    m_current_frame_count_ms = 0;
                    m_on_beat = 5;
                    PlaySound(m_assets.clap_assist_audio);
                }
                break;
            }
            default: {
                break;
            }
        };
    }
private:
    game_state_t m_game_state;
    uint8_t m_current_selected_option;
    bool m_key_down;
    assets_t m_assets;
    std::chrono::time_point<std::chrono::steady_clock> m_frame_delta_ms;
    uint16_t m_current_frame_count_ms;
    int16_t m_on_beat;
};

#endif