#ifndef ON_UPDATE_HPP
#define ON_UPDATE_HPP

inline void rhythm_game_t::on_update_menu() {
  if (!m_key_down && IsKeyDown(KEY_DOWN)) {
    m_current_selected_option++;
    if (m_current_selected_option >= MENU_OPTION_COUNT) {
      m_current_selected_option = 0;
    }
    m_key_down = true;
  } else if (!m_key_down && IsKeyDown(KEY_UP)) {
    if (m_current_selected_option == menu_options_t::start_song_selection) {
      m_current_selected_option = menu_options_t::exit_game;
    } else {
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
      m_timing_metadata.measure_line_end = {SCREEN_WIDTH, SCREEN_HEIGHT};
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
}

inline void rhythm_game_t::on_update_song_selection() {
  if (!m_key_down && IsKeyDown(KEY_DOWN)) {
    m_current_selected_option++;
    if (m_current_selected_option >= CHARTS_SIZE) {
      m_current_selected_option = 0;
    }
    m_key_down = true;
  } else if (!m_key_down && IsKeyDown(KEY_UP)) {
    if (m_current_selected_option == 0) {
      m_current_selected_option = (CHARTS_SIZE - 1);
    } else {
      m_current_selected_option--;
    }
    m_key_down = true;
  }

  if (IsKeyPressed(KEY_ENTER)) {
      m_current_chart_index_playing = m_current_selected_option;
      m_game_state = game_state_t::playing;
  }

  if (IsKeyUp(KEY_DOWN) && IsKeyUp(KEY_UP)) {
    m_key_down = false;
  }
}

inline void rhythm_game_t::on_update_bpm_test() {
 uint16_t ms_since_last_frame = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - m_timing_metadata.frame_delta_ms).count();
                m_timing_metadata.current_frame_count_ms_measure_line += ms_since_last_frame;
                if (IsKeyDown(KEY_ONE)) {
                    m_timing_metadata.bpm_test_resolution = 1.0;
                }
                if (IsKeyDown(KEY_FOUR)) {
                    m_timing_metadata.bpm_test_resolution = 4.0;
                }
                if (IsKeyDown(KEY_EIGHT)) {
                    m_timing_metadata.bpm_test_resolution = 8.0;
                }
                if (IsKeyDown(KEY_NINE)) {
                    m_timing_metadata.bpm_test_resolution = 16.0;
                }
                if (IsKeyDown(KEY_ZERO)) {
                    m_timing_metadata.bpm_test_resolution = 32.0;
                }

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
                    ((static_cast<double>(TARGET_FRAMERATE) / (m_timing_metadata.bpm_test_resolution * m_timing_metadata.bpm)) / static_cast<double>(SCREEN_HEIGHT)))) {
                    if (m_timing_metadata.measure_line_start.y <= 1.0f) {
                        m_timing_metadata.measure_line_start.y = SCREEN_HEIGHT;
                        m_timing_metadata.on_beat = 5;
                        PlaySound(m_assets.clap_assist_audio);
                    }
                    m_timing_metadata.measure_line_start.y -= 1.0f + static_cast<float>(m_timing_metadata.current_frame_count_ms_measure_line) /  static_cast<float>(1000.0 *
                    ((static_cast<double>(TARGET_FRAMERATE) / m_timing_metadata.bpm) / (m_timing_metadata.bpm_test_resolution * static_cast<double>(SCREEN_HEIGHT))));

                    m_timing_metadata.measure_line_end.y = m_timing_metadata.measure_line_start.y;
                    m_timing_metadata.current_frame_count_ms_measure_line = 0;
                }
}

inline void rhythm_game_t::on_update_note_playing_test() {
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
    PlaySound(
        m_assets.note_sounds[static_cast<size_t>(m_current_midi_note_played)]);
  }
}

void rhythm_game_t::on_update_playing_song() {
   auto& current_chart = m_loaded_charts[m_current_chart_index_playing];

   on_playing_chart(current_chart, m_timing_metadata.current_32nd_tick, m_assets);
   if (m_timing_metadata.current_frame_count_ms >= static_cast<uint16_t>(1000.0 * ((static_cast<double>(TARGET_FRAMERATE) /
                                   (32.0 *
                                    current_chart.bpm)) /
                                  static_cast<double>(SCREEN_HEIGHT)))) {

      m_timing_metadata.current_32nd_tick++;
      m_timing_metadata.current_frame_count_ms = 0;

   }
}

#endif
