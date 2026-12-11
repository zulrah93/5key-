#ifndef GAME_HPP
#define GAME_HPP

#include <assets_t.hpp>
#include <wave_t.hpp>
#include <chrono>
#include <iostream>

//1408 x 881
static constexpr size_t SCREEN_WIDTH{1408};
static constexpr size_t SCREEN_HEIGHT{881};
static constexpr size_t TARGET_FRAMERATE{60};
static constexpr size_t LARGE_TEXT_FONT{80};
static constexpr size_t MEDIUM_TEXT_FONT{40};
static constexpr size_t REGULAR_TEXT_FONT{20};
static constexpr size_t MENU_X_POSITION{(SCREEN_WIDTH/3) + 128};
static constexpr size_t MENU_Y_TITLE_POSITION{40};

enum game_state_t : uint8_t {
    menu = 0,
    song_selection = 2,
    bpm_test_screen = 2,
    note_playing_test_screen = 3,
    playing = 4,
    scoring_screen = 5
};

enum menu_options_t : uint8_t {
    start_song_selection = 0,
    bpm_test = 1,
    note_playing_test = 2,
    exit_game = 3
};

static constexpr size_t MENU_OPTION_COUNT{4};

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
        //RLAPI Wave LoadWaveFromMemory(const char *fileType, const unsigned char *fileData, int dataSize); // Load wave from memory buffer, fileType refers to extension: i.e. '.wav'
        m_assets.clap_assist_audio = LoadSound("assets/GameplayAssist clap.ogg");
        // Start generating the synth note sounds...
        const size_t PCM_BUFFER_SIZE{44100 * 10};
        uint8_t* pcm_buffer = new uint8_t[PCM_BUFFER_SIZE];
        memset(pcm_buffer, 0, sizeof(PCM_BUFFER_SIZE));
        for (int32_t midi_note_id  = 0; midi_note_id < 127; midi_note_id++) {
            wave_file_t note_generator;
            note_generator.set_bits_per_sample(32);
            note_generator.set_number_of_channels(1);
            note_generator.set_sample_rate(44100);
            memset(pcm_buffer, 0, sizeof(PCM_BUFFER_SIZE));
            if (!note_generator.generate_wave(wave_type_t::sawtooth, static_cast<uint32_t>(44100.0 * 0.3),
                        helper::midi_note_id_to_frequency(midi_note_id), 0.8)) {
                continue;
            }
            size_t length{};
            if (!note_generator.save(pcm_buffer, length)) {
                continue;
            }
            const Wave wave = LoadWaveFromMemory(".wav", pcm_buffer, static_cast<int32_t>(length));
            m_assets.note_sounds[midi_note_id] = LoadSoundFromWave(wave);
            m_assets.note_samples[midi_note_id] = LoadWaveSamples(wave);
            UnloadWave(wave);
        }
        delete[] pcm_buffer;
        m_frame_delta_ms = std::chrono::steady_clock::now();
    }

    ~rhythm_game_t() {
        UnloadSound(m_assets.clap_assist_audio);
        for (size_t midi_note_id{}; midi_note_id < 127; midi_note_id++) {
            UnloadSound(m_assets.note_sounds[midi_note_id]);
            UnloadWaveSamples(m_assets.note_samples[midi_note_id]);
        }
        CloseAudioDevice();
    }

    void on_update() {
        switch (m_game_state) {
            case game_state_t::menu: {
                if (!m_key_down && IsKeyDown(KEY_DOWN)) {
                    m_current_selected_option++;
                    if  (m_current_selected_option >= MENU_OPTION_COUNT) {
                        m_current_selected_option = menu_options_t::start_song_selection;
                    }
                    m_key_down = true;
                }
                else if (!m_key_down && IsKeyDown(KEY_UP)) {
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
                            m_game_state = game_state_t::song_selection;
                            break;
                        }
                        case menu_options_t::bpm_test: {
                            m_game_state = game_state_t::bpm_test_screen;
                            break;
                        }
                        case menu_options_t::note_playing_test: {
                            m_game_state = game_state_t::note_playing_test_screen;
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
            case game_state_t::bpm_test_screen: {
                if (IsKeyDown(KEY_DOWN)) {
                    m_test_bpm -= 0.5;
                   if (m_test_bpm < 0.0) {
                       m_test_bpm = 999.0;
                   }
                }
                else if (IsKeyDown(KEY_UP)) {
                    m_test_bpm += 0.5;
                    if (m_test_bpm >= 999.0) {
                        m_test_bpm = 0.0;
                    }
                }
                break;
            }
            case game_state_t::note_playing_test_screen: {
                int32_t key_value = GetKeyPressed();
                if (key_value == 0) {
                    key_value = -1;
                }
                if (key_value >= 0) {
                    m_current_midi_note_played = key_value % 128;
                    m_key_down = true;
                }

                if (m_key_down && (m_current_midi_note_played >= 0)) {
                    m_key_down = false;
                    m_osc_draw_frames_left = 30;
                    PlaySound(m_assets.note_sounds[static_cast<size_t>(m_current_midi_note_played)]);
                }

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
                            MEDIUM_TEXT_FONT, 0.0, (m_current_selected_option == menu_options_t::start_song_selection) ? GREEN : BLACK);
                DrawTextEx(m_assets.font, "BPM Clap Assist Test", {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 300 + 40},
                           MEDIUM_TEXT_FONT, 0.0, (m_current_selected_option == menu_options_t::bpm_test) ? GREEN : BLACK);
                DrawTextEx(m_assets.font, "Sound Play Note Test", {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 300 + 80},
                           MEDIUM_TEXT_FONT, 0.0, (m_current_selected_option == menu_options_t::note_playing_test) ? GREEN : BLACK);
                DrawTextEx(m_assets.font, "Exit", {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 300 + 120},
                            MEDIUM_TEXT_FONT, 0.0, (m_current_selected_option == menu_options_t::exit_game) ? GREEN : BLACK);

                //Draw arrows for visual appeal
                DrawTexture(m_assets.left_up_arrow_texture, 10, 50, WHITE);
                DrawTexture(m_assets.right_up_arrow_texture, SCREEN_WIDTH - 100, 50, WHITE);
                DrawTexture(m_assets.left_down_arrow_texture, 10,  SCREEN_HEIGHT - 200, WHITE);
                DrawTexture(m_assets.right_down_arrow_texture, SCREEN_WIDTH - 100, SCREEN_HEIGHT - 200, WHITE);
                break;
            }
            case game_state_t::bpm_test_screen: {
                DrawTexture(m_assets.left_down_arrow_rec_texture, SCREEN_WIDTH / 3, 50, WHITE);
                DrawTexture(m_assets.left_up_arrow_rec_texture, (SCREEN_WIDTH / 3) + 100, 50, WHITE);
                DrawTexture(m_assets.center_arrow_rec_texture, (SCREEN_WIDTH / 3) +  180, 50, WHITE);
                DrawTexture(m_assets.right_down_arrow_rec_texture, (SCREEN_WIDTH / 3) +  260,  50, WHITE);
                DrawTexture(m_assets.right_up_arrow_rec_texture, (SCREEN_WIDTH / 3) +  340, 50, WHITE);

                if (m_on_beat >= 0) {
                    DrawTexture(m_assets.center_arrow_rec_texture, (SCREEN_WIDTH / 3) + 180, (SCREEN_HEIGHT / 2) - 80, WHITE);
                    m_on_beat--;
                }

                DrawTextEx(m_assets.font, std::format("[Up Arrow To Increase BPM] [      BPM: {:.2f}      ] [Down Arrow To Decrease BPM]", m_test_bpm).c_str(), {200,  (SCREEN_HEIGHT / 2) + 80}, REGULAR_TEXT_FONT + 10, 0.0, BLACK);
                if (m_current_frame_count_ms >= static_cast<uint16_t>(1000.0 * (static_cast<double>(TARGET_FRAMERATE) / m_test_bpm))) {
                    m_current_frame_count_ms = 0;
                    m_on_beat = 5;
                    PlaySound(m_assets.clap_assist_audio);
                }
                break;
            }
            case game_state_t::note_playing_test_screen: {
                DrawTextEx(m_assets.font,
                    (m_current_midi_note_played == -1) ? "No Note is Currently Playing..."
                                : std::format("Playing Midi Note Id: {}", m_current_midi_note_played).c_str(),
                     {(SCREEN_WIDTH / 2) - 280, (SCREEN_HEIGHT / 2) - 80}, MEDIUM_TEXT_FONT, 0.0, PURPLE);

                DrawTextEx(m_assets.font, std::format("", m_current_midi_note_played).c_str(),
                     {(SCREEN_WIDTH / 2) - 220, (SCREEN_HEIGHT / 2) - 80}, REGULAR_TEXT_FONT, 0.0, PURPLE);

                if (m_osc_draw_frames_left > 0) {
                    render_current_note_waveform_playing();
                    m_osc_draw_frames_left--;
                }
                else {
                    m_current_midi_note_played = -1;
                }
                break;
            }
            case game_state_t::playing: {
                break;
            }
            default: {
                break;
            }
        };
    }
private:

    void render_current_note_waveform_playing() {
        const size_t sample_size = m_assets.note_sounds[static_cast<size_t>(m_current_midi_note_played)].frameCount;
        const float* samples = m_assets.note_samples[static_cast<size_t>(m_current_midi_note_played)];
        for (size_t x = 0; x < sample_size; x++) {
            double true_x{(static_cast<double>(x) / static_cast<double>(sample_size)) * SCREEN_WIDTH};
            const float current_normalized_sample = ((samples[x] + 1.0) / 2.0f);
            DrawPixel(x,(current_normalized_sample * SCREEN_HEIGHT) + (400), RED);
            for (int32_t y = static_cast<int32_t>(current_normalized_sample * (SCREEN_HEIGHT)) + (400); y < SCREEN_HEIGHT; y++) {
                DrawPixel(static_cast<int32_t>(true_x), y, RED);
            }
        }
    }

    game_state_t m_game_state;
    uint8_t m_current_selected_option;
    bool m_key_down;
    assets_t m_assets;
    std::chrono::time_point<std::chrono::steady_clock> m_frame_delta_ms;
    uint16_t m_current_frame_count_ms;
    int16_t m_on_beat;
    double m_test_bpm{80.0};
    int32_t m_current_midi_note_played{-1};
    int32_t m_osc_draw_frames_left{-1}; // How many frames to draw wave as oscilloscope
};

#endif