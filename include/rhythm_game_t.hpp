#ifndef GAME_HPP
#define GAME_HPP

#include <timing_metadata_t.hpp>
#include <assets_t.hpp>
#include <charts.hpp>
#include <wave_t.hpp>
#include <chrono>
#include <iostream>

//1408 x 881
static constexpr size_t SCREEN_WIDTH{1408};
static constexpr size_t SCREEN_HEIGHT{800};
static constexpr size_t TARGET_FRAMERATE{60};
static constexpr size_t LARGE_TEXT_FONT{80};
static constexpr size_t MEDIUM_TEXT_FONT{40};
static constexpr size_t REGULAR_TEXT_FONT{20};
static constexpr size_t MENU_X_POSITION{(SCREEN_WIDTH/3) + 128};
static constexpr size_t MENU_Y_TITLE_POSITION{40};

enum game_state_t : uint8_t {
    menu = 0,
    song_selection = 2,
    bpm_test_screen = 3,
    note_playing_test_screen = 4,
    playing = 5,
    scoring_screen = 6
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
                                                                                m_key_down{false} {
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
        load_synth_assets();
        m_timing_metadata = {};
        m_timing_metadata.frame_delta_ms = std::chrono::steady_clock::now();
        m_timing_metadata.bpm = 80.0;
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
                            m_timing_metadata.measure_line_start = {0.0f, SCREEN_HEIGHT};
                            m_timing_metadata.measure_line_end = {SCREEN_WIDTH, SCREEN_HEIGHT };
                            std::cout <<  (1000 * ((static_cast<double>(TARGET_FRAMERATE) / m_timing_metadata.bpm) / static_cast<double>(SCREEN_HEIGHT))) << " ms" << std::endl;
                            m_game_state = game_state_t::bpm_test_screen;
                            break;
                        }
                        case menu_options_t::note_playing_test: {
                            if (!m_assets.synth_assets_loaded) {
                                m_assets.synth_assets_loaded = m_synth_assets_future.get();
                            }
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
            case game_state_t::song_selection: {
                break;
            }
            case game_state_t::playing: {

                break;
            }
            case game_state_t::bpm_test_screen: {
                uint16_t ms_since_last_frame = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - m_timing_metadata.frame_delta_ms).count();
                m_timing_metadata.current_frame_count_ms_measure_line += ms_since_last_frame;
                if (IsKeyDown(KEY_DOWN)) {
                    m_timing_metadata.bpm -= 0.5;
                   if (m_timing_metadata.bpm < 0.0) {
                       m_timing_metadata.bpm = 999.0;
                   }
                    m_timing_metadata.measure_line_start.y = SCREEN_HEIGHT;
                }
                else if (IsKeyDown(KEY_UP)) {
                    m_timing_metadata.bpm += 0.5;
                    if (m_timing_metadata.bpm >= 999.0) {
                        m_timing_metadata.bpm = 0.0;
                    }
                    m_timing_metadata.measure_line_start.y = SCREEN_HEIGHT;
                }
                if (m_timing_metadata.current_frame_count_ms_measure_line >= static_cast<uint16_t>(1000.0 *
                    ((static_cast<double>(TARGET_FRAMERATE) / m_timing_metadata.bpm) / static_cast<double>(SCREEN_HEIGHT)))) {
                    if (m_timing_metadata.measure_line_start.y <= 1.0f) {
                        m_timing_metadata.measure_line_start.y = SCREEN_HEIGHT;
                    }
                    m_timing_metadata.measure_line_start.y -= 1.0f + static_cast<float>(m_timing_metadata.current_frame_count_ms_measure_line) /  static_cast<float>(1000.0 *
                    ((static_cast<double>(TARGET_FRAMERATE) / m_timing_metadata.bpm) / static_cast<double>(SCREEN_HEIGHT)));

                    m_timing_metadata.measure_line_end.y = m_timing_metadata.measure_line_start.y;
                    m_timing_metadata.current_frame_count_ms_measure_line = 0;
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
                    m_timing_metadata.osc_draw_frames_left = 30;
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
        uint16_t ms_since_last_frame = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - m_timing_metadata.frame_delta_ms).count();
        m_timing_metadata.frame_delta_ms = std::chrono::steady_clock::now();
        m_timing_metadata.current_frame_count_ms += ms_since_last_frame;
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
                DrawLineV(m_timing_metadata.measure_line_start, m_timing_metadata.measure_line_end, PURPLE);

                if (m_timing_metadata.on_beat >= 0) {
                    DrawTexture(m_assets.center_arrow_rec_texture, (SCREEN_WIDTH / 3) + 180, (SCREEN_HEIGHT / 2) - 80, WHITE);
                    m_timing_metadata.on_beat--;
                }

                DrawTextEx(m_assets.font, std::format("[Up Arrow To Increase BPM] [      BPM: {:.2f}      ] [Down Arrow To Decrease BPM]", m_timing_metadata.bpm).c_str(), {200,  (SCREEN_HEIGHT / 2) + 80}, REGULAR_TEXT_FONT + 10, 0.0, BLACK);
                if (m_timing_metadata.current_frame_count_ms >= static_cast<uint16_t>(1000.0 * (static_cast<double>(TARGET_FRAMERATE) / m_timing_metadata.bpm))) {
                    m_timing_metadata.current_frame_count_ms = 0;
                    m_timing_metadata.on_beat = 5;
                 //   PlaySound(m_assets.clap_assist_audio);
                }
                break;
            }
            case game_state_t::note_playing_test_screen: {

                DrawTextEx(m_assets.font,
                    (m_current_midi_note_played == -1) ? "No Note is Currently Playing..."
                                : std::format("Playing Midi Note Id: {}", m_current_midi_note_played).c_str(),
                     {(SCREEN_WIDTH / 2) - 250, (SCREEN_HEIGHT / 2) - 80}, MEDIUM_TEXT_FONT, 0.0, PURPLE);

                DrawTextEx(m_assets.font, std::format("", m_current_midi_note_played).c_str(),
                     {(SCREEN_WIDTH / 2) - 250, (SCREEN_HEIGHT / 2) - 80}, REGULAR_TEXT_FONT, 0.0, PURPLE);

                if (m_timing_metadata.osc_draw_frames_left > 0) {
                    render_current_note_waveform_playing();
                    m_timing_metadata.osc_draw_frames_left--;
                }
                else {
                    m_current_midi_note_played = -1;
                }
                break;
            }
            case game_state_t::song_selection: {
                DrawTextEx(m_assets.font, "Song Selection:", {MENU_X_POSITION - 200, MENU_Y_TITLE_POSITION}, LARGE_TEXT_FONT, 0.0, PURPLE);
                int32_t y{};
                for (auto& song_title : IN_GAME_CHARTS) {
                    DrawTextEx(m_assets.font, song_title,
                           {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 250.0f + y},
                           MEDIUM_TEXT_FONT, 0.0, BLACK);
                    y += 120;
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
        DrawRectangleLines(130, SCREEN_HEIGHT - 250, SCREEN_WIDTH - 200, 600, PURPLE);
        DrawTextEx(m_assets.font, "Audio Waveform View", {(static_cast<float>(SCREEN_WIDTH) / 2.0) - 80, SCREEN_HEIGHT - 280}, REGULAR_TEXT_FONT, 0.0f, BLACK);
        const size_t sample_size = m_assets.note_sounds[static_cast<size_t>(m_current_midi_note_played)].frameCount;
        const float* samples = m_assets.note_samples[static_cast<size_t>(m_current_midi_note_played)];
        for (size_t x = 0; x < sample_size; x++) {
            double true_x{(static_cast<double>(x) / static_cast<double>(sample_size)) * (static_cast<float>(SCREEN_WIDTH) / 1.20f)};
            const float current_normalized_sample = (samples[x] + 1.0f) / 2.0f;
            DrawPixel(static_cast<int32_t>(true_x) + 150,static_cast<int32_t>(current_normalized_sample * SCREEN_HEIGHT) + (500), PURPLE);
            for (int32_t y = static_cast<int32_t>(current_normalized_sample * (SCREEN_HEIGHT)) + (500); y < (SCREEN_HEIGHT - 50); y++) {
                DrawPixel(static_cast<int32_t>(true_x) + 150, y, PURPLE);
            }
        }
    }

    void load_synth_assets() {

       auto detune = [](double x) {

            if (x < 0.0) {
                x = 0.0;
            }
            if (x > 1.0) {
                x = 1.0;
            }

            // https://www.adamszabo.com/internet/adam_szabo_how_to_emulate_the_super_saw.pdf

            return (10028.7312891634 * std::pow(x, 11.0)) -
                   (50818.8652045924 * std::pow(x, 10.0)) +
                   (111363.4808729368 * std::pow(x, 9.0)) -
                   (138150.6761080548 * std::pow(x, 8.0)) +
                   (106649.6679158292 * std::pow(x, 7.0)) -
                   (53046.9642751875 * pow(x, 6)) +
                   (17019.9518580080 * std::pow(x, 5.0)) -
                   (3425.0836591318 * std::pow(x, 4.0)) +
                   (404.2703938388 * std::pow(x, 3.0)) -
                   (24.1878824391 * std::pow(x, 2.0)) +
                   (0.6717417634 * std::pow(x, 2.0)) + 0.0030115596;
      };
      m_synth_assets_future = std::async(std::launch::async, [&]() {

        // Start generating the synth note sounds...
        const size_t PCM_BUFFER_SIZE{44100 * 10};
        uint8_t *pcm_buffer = new uint8_t[PCM_BUFFER_SIZE];
        memset(pcm_buffer, 0, sizeof(PCM_BUFFER_SIZE));
        std::cout << "About to load midi notes" << std::endl;
        for (midi_note_id_t midi_note_id = 0; midi_note_id < 127;
             midi_note_id++) {
          wave_file_t note_generator;
          note_generator.set_bits_per_sample(32);
          note_generator.set_number_of_channels(1);
          const uint32_t sample_rate{44100};
          note_generator.set_sample_rate(sample_rate);
          memset(pcm_buffer, 0, sizeof(PCM_BUFFER_SIZE));
          // Supersaw example -- hopefully :P
          constexpr double detune_amount = 0.0;
          synth_config_t configuration;

          configuration.oscillator_a.operator_type = carrier;
          configuration.oscillator_a.wave_type = wave_type_t::sawtooth;
          configuration.oscillator_a.frequency =
              helper::midi_note_id_to_frequency(midi_note_id) *
              (1.0 - (0.88997686 * detune(detune_amount)));
          configuration.oscillator_a.osc_to_modulate =
              oscillator_selection_t::none_selected;

          configuration.oscillator_b.operator_type = carrier;
          configuration.oscillator_b.wave_type = wave_type_t::sawtooth;
          configuration.oscillator_b.frequency =
              helper::midi_note_id_to_frequency(midi_note_id) *
              (1.0 - (0.93711560 * detune(detune_amount)));
          configuration.oscillator_b.osc_to_modulate =
              oscillator_selection_t::none_selected;

          configuration.oscillator_c.operator_type = carrier;
          configuration.oscillator_c.wave_type = wave_type_t::sawtooth;
          configuration.oscillator_c.frequency =
              helper::midi_note_id_to_frequency(midi_note_id) *
              (1.0 - (0.98047643 * detune(detune_amount)));
          configuration.oscillator_c.osc_to_modulate =
              oscillator_selection_t::none_selected;

          configuration.oscillator_d.operator_type = carrier;
          configuration.oscillator_d.wave_type = wave_type_t::sawtooth;
          configuration.oscillator_d.frequency =
              helper::midi_note_id_to_frequency(midi_note_id);
          configuration.oscillator_d.osc_to_modulate =
              oscillator_selection_t::none_selected;

          configuration.oscillator_e.operator_type = carrier;
          configuration.oscillator_e.wave_type = wave_type_t::sawtooth;
          configuration.oscillator_e.frequency =
              helper::midi_note_id_to_frequency(midi_note_id) *
              (1.0 - (1.01991221 * detune(detune_amount)));
          configuration.oscillator_e.osc_to_modulate =
              oscillator_selection_t::none_selected;

          configuration.oscillator_f.operator_type = carrier;
          configuration.oscillator_f.wave_type = wave_type_t::sawtooth;
          configuration.oscillator_f.frequency =
              helper::midi_note_id_to_frequency(midi_note_id) *
              (1.0 - (1.06216538 * detune(detune_amount)));
          configuration.oscillator_f.osc_to_modulate =
              oscillator_selection_t::none_selected;

          configuration.oscillator_g.operator_type = carrier;
          configuration.oscillator_g.wave_type = wave_type_t::sawtooth;
          configuration.oscillator_g.frequency =
              helper::midi_note_id_to_frequency(midi_note_id) *
              (1.0 - (1.10745242 * detune(detune_amount)));
          configuration.oscillator_g.osc_to_modulate =
              oscillator_selection_t::none_selected;

          const size_t synth_sample_size = static_cast<uint32_t>(44100.0 * 0.4);

          configuration.apply_bitcrusher_effect = false;

          constexpr const double volume{0.10};
          if (!note_generator.generate_synth(synth_sample_size, volume,
                                             configuration)) {
            continue;
          }

          size_t length{};
          if (!note_generator.save(pcm_buffer, length)) {
            continue;
          }

          const Wave wave = LoadWaveFromMemory(".wav", pcm_buffer,
                                               static_cast<int32_t>(length));
          m_assets.note_sounds[midi_note_id] = LoadSoundFromWave(wave);
          m_assets.note_samples[midi_note_id] = LoadWaveSamples(wave);
          UnloadWave(wave);
        }
        delete[] pcm_buffer;
#if 0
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
           if (!note_generator.generate_wave(wave_type_t::sawtooth | wave_type_t::sine, static_cast<uint32_t>(44100.0 * 0.3),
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
#endif
        return true;
      });
    }

    game_state_t m_game_state;
    uint8_t m_current_selected_option;
    bool m_key_down;
    assets_t m_assets;
    midi_note_id_t m_current_midi_note_played{-1};
    timing_metadata_t m_timing_metadata;
    std::future<bool> m_synth_assets_future;
};

#endif