#ifndef GAME_HPP
#define GAME_HPP

#include <timing_metadata_t.hpp>
#include <wave_t.hpp>
#include <chrono>

//1408 x 881
static constexpr size_t SCREEN_WIDTH{1408};
static constexpr size_t SCREEN_HEIGHT{800};
static constexpr size_t TARGET_FRAMERATE{60};
static constexpr size_t LARGE_TEXT_FONT{80};
static constexpr size_t MEDIUM_TEXT_FONT{40};
static constexpr size_t REGULAR_TEXT_FONT{20};
static constexpr size_t MENU_X_POSITION{(SCREEN_WIDTH/3) + 128};
static constexpr size_t MENU_Y_TITLE_POSITION{40};
static constexpr size_t RECEPT_WIDTH{100};
static constexpr size_t RECEPT_HEIGHT{RECEPT_WIDTH};
static constexpr size_t RECEPT_Y_OFFSET{(SCREEN_HEIGHT / 2) - RECEPT_HEIGHT};
static constexpr size_t LEFT_DOWN_X_POS{220};
static constexpr size_t LEFT_UP_X_POS{420};
static constexpr size_t CENTER_X_POS{620};
static constexpr size_t RIGHT_DOWN_X_POS{820};
static constexpr size_t RIGHT_UP_X_POS{1020};

#include <charts.hpp>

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
        srand(time(nullptr));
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
        load_charts();
        m_timing_metadata = {};
        m_timing_metadata.frame_delta_ms = std::chrono::steady_clock::now();
        m_timing_metadata.bpm = 80.0;
        m_timing_metadata.bpm_test_resolution = 1.0;
    }

    ~rhythm_game_t() {
        for (auto& chart : m_loaded_charts) {
            free_chart(chart);
        }
        UnloadSound(m_assets.clap_assist_audio);
        for (size_t midi_note_id{}; midi_note_id < 127; midi_note_id++) {
            UnloadSound(m_assets.note_sounds[midi_note_id]);
            UnloadWaveSamples(m_assets.note_samples[midi_note_id]);
        }
        CloseAudioDevice();
    }

    void on_update() {
        m_timing_metadata.ms_since_last_frame = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - m_timing_metadata.frame_delta_ms).count();
        m_timing_metadata.frame_delta_ms = std::chrono::steady_clock::now();
        m_timing_metadata.current_frame_count_ms += m_timing_metadata.ms_since_last_frame;
        switch (m_game_state) {
            case game_state_t::menu: {
                on_update_menu();
                break;
            }
            case game_state_t::song_selection: {
                on_update_song_selection();
                break;
            }
            case game_state_t::playing: {
                on_update_playing_song();
                break;
            }
            case game_state_t::bpm_test_screen: {
                on_update_bpm_test();
                break;
            }
            case game_state_t::note_playing_test_screen: {
                on_update_note_playing_test();
                break;
            }
            default: {
                break;
            }
        }
    }
    void on_render() {
        DrawFPS(0, 0);
        switch (m_game_state) {
            case game_state_t::menu: {
                on_render_menu();
                break;
            }
            case game_state_t::bpm_test_screen: {
                on_render_bpm_test();
                break;
            }
            case game_state_t::note_playing_test_screen: {
                on_render_note_playing_test();
                break;
            }
            case game_state_t::song_selection: {
                on_render_song_selection();
                break;
            }
            case game_state_t::playing: {
                on_render_playing_song();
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

          const size_t synth_sample_size = static_cast<uint32_t>(44100.0 * 0.6);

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

        return true;
      });
    }

    void load_charts() {
        chart_t c_scale_chart{};
        c_scale_chart.bpm = 80.0;
        size_t chart_length{(8*32) * 2}; // 8 quarter notes and 4 quarter rests
        initialize_chart(chart_length,  c_scale_chart);
        size_t index{};
        midi_note_id_t start_midi_note{72}; // C5;
        size_t prior_index = index;
        while (index < chart_length) {
            size_t prior_index = index;
            const note_type_t note_type = static_cast<note_type_t>(rand() % 5);
            for (index; index < (prior_index + 32); index++) {
                c_scale_chart.notes[index].note_id = start_midi_note;
                c_scale_chart.notes[index].note_type = note_type;
            }
            prior_index = index;
            for (index = prior_index+1; index < (prior_index + 32); index++) {
                c_scale_chart.notes[index].note_id = -1;
            }
            start_midi_note += 2;
        }
        m_loaded_charts.push_back(c_scale_chart);


        chart_t faster_c_scale_chart{};
        faster_c_scale_chart.bpm = 222.2;
        initialize_chart(chart_length,  faster_c_scale_chart);
        index = 0;
        start_midi_note = 72; // C5
        while (index < chart_length) {
            size_t prior_index = index;
            const note_type_t note_type = static_cast<note_type_t>(rand() % 5);
            for (index; index < (prior_index + 32); index++) {
                faster_c_scale_chart.notes[index].note_id = start_midi_note;
                faster_c_scale_chart.notes[index].note_type = note_type;
            }
            prior_index = index;
            for (index = prior_index+1; index < (prior_index + 32); index++) {
                faster_c_scale_chart.notes[index].note_id = -1;
            }

            start_midi_note += 2;
        }
        m_loaded_charts.push_back(faster_c_scale_chart);
    }

    void on_update_menu();

    void on_update_song_selection();

    void on_update_bpm_test();

    void on_update_note_playing_test();

    void on_update_playing_song();

    void on_render_menu();

    void on_render_bpm_test();

    void on_render_note_playing_test();

    void on_render_song_selection();

    void on_render_playing_song();

    game_state_t m_game_state;
    uint8_t m_current_selected_option; // Reused for various menus to avoid multiple vars
    bool m_key_down;
    assets_t m_assets;
    midi_note_id_t m_current_midi_note_played{-1};
    timing_metadata_t m_timing_metadata;
    std::future<bool> m_synth_assets_future;
    std::vector<chart_t> m_loaded_charts;
    int64_t m_current_chart_index_playing{-1};
};

#include <on_update.hpp>
#include <on_render.hpp>

#endif