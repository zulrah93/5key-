#ifndef ON_RENDER_HPP
#define ON_RENDER_HPP


inline void rhythm_game_t::on_render_menu() {
  // Draw menu
  DrawTextEx(m_assets.font, "5key++", {MENU_X_POSITION, MENU_Y_TITLE_POSITION},
             LARGE_TEXT_FONT, 0.0, PURPLE);
  DrawTextEx(m_assets.font, "Start Song Selection",
             {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 250},
             MEDIUM_TEXT_FONT, 0.0,
             (m_current_selected_option == menu_options_t::start_song_selection)
                 ? GREEN
                 : BLACK);
  DrawTextEx(m_assets.font, "BPM Clap Assist Test",
             {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 300 + 40},
             MEDIUM_TEXT_FONT, 0.0,
             (m_current_selected_option == menu_options_t::bpm_test) ? GREEN
                                                                     : BLACK);
  DrawTextEx(m_assets.font, "Sound Play Note Test",
             {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 300 + 80},
             MEDIUM_TEXT_FONT, 0.0,
             (m_current_selected_option == menu_options_t::note_playing_test)
                 ? GREEN
                 : BLACK);
  DrawTextEx(m_assets.font, "Exit",
             {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 300 + 120},
             MEDIUM_TEXT_FONT, 0.0,
             (m_current_selected_option == menu_options_t::exit_game) ? GREEN
                                                                      : BLACK);

  // Draw arrows for visual appeal
  DrawTexture(m_assets.left_up_arrow_texture, 10, 50, WHITE);
  DrawTexture(m_assets.right_up_arrow_texture, SCREEN_WIDTH - 100, 50, WHITE);
  DrawTexture(m_assets.left_down_arrow_texture, 10, SCREEN_HEIGHT - 200, WHITE);
  DrawTexture(m_assets.right_down_arrow_texture, SCREEN_WIDTH - 100,
              SCREEN_HEIGHT - 200, WHITE);
}

inline void rhythm_game_t::on_render_bpm_test() {
  DrawLineV(m_timing_metadata.measure_line_start,
            m_timing_metadata.measure_line_end, PURPLE);

  if (m_timing_metadata.on_beat >= 0) {
    DrawTexture(m_assets.center_arrow_rec_texture, (SCREEN_WIDTH / 3) + 180,
                (SCREEN_HEIGHT / 2) - 80, WHITE);
    m_timing_metadata.on_beat--;
  }

  DrawTextEx(m_assets.font,
             std::format("[Up Arrow To Increase BPM] [      BPM: {:.2f}      ] "
                         "[Down Arrow To Decrease BPM]",
                         m_timing_metadata.bpm)
                 .c_str(),
             {80, (SCREEN_HEIGHT / 2) + 80}, REGULAR_TEXT_FONT + 10, 0.0,
             BLACK);
  DrawTextEx(m_assets.font,
             "Press [1] Every Beat\nPress [4] Every Quarter\nPress [8] Every "
             "Eighth\nPress [9] Every Sixteenth\nPress [0] Every Thirty Second",
             {(SCREEN_WIDTH / 2) - 150, 10}, REGULAR_TEXT_FONT + 10, 0.0,
             BLACK);
}

inline void rhythm_game_t::on_render_note_playing_test() {
  DrawTextEx(
      m_assets.font,
      (m_current_midi_note_played == -1)
          ? "No Note is Currently Playing..."
          : std::format("Playing Midi Note Id: {}", m_current_midi_note_played)
                .c_str(),
      {(SCREEN_WIDTH / 2) - 250, (SCREEN_HEIGHT / 2) - 80}, MEDIUM_TEXT_FONT,
      0.0, PURPLE);

  DrawTextEx(m_assets.font, std::format("", m_current_midi_note_played).c_str(),
             {(SCREEN_WIDTH / 2) - 250, (SCREEN_HEIGHT / 2) - 80},
             REGULAR_TEXT_FONT, 0.0, PURPLE);

  if (m_timing_metadata.osc_draw_frames_left > 0) {
    render_current_note_waveform_playing();
    m_timing_metadata.osc_draw_frames_left--;
  } else {
    m_current_midi_note_played = -1;
  }
}

inline void rhythm_game_t::on_render_song_selection() {
  DrawTextEx(m_assets.font,
             "Song Selection:", {MENU_X_POSITION - 200, MENU_Y_TITLE_POSITION},
             LARGE_TEXT_FONT, 0.0, PURPLE);
  int32_t y{};
  for (size_t index{}; index < CHARTS_SIZE; index++) {
    auto &song_title = IN_GAME_CHARTS[index];
    DrawTextEx(m_assets.font, song_title,
               {MENU_X_POSITION - 80, MENU_Y_TITLE_POSITION + 250.0f + y},
               MEDIUM_TEXT_FONT, 0.0,
               (m_current_selected_option == index) ? GREEN : BLACK);
    y += 120;
  }
}

inline void rhythm_game_t::on_render_playing_song() {
    //Draw the square receptacles
    DrawRectangleLines(LEFT_DOWN_X_POS, RECEPT_Y_OFFSET, RECEPT_WIDTH, RECEPT_HEIGHT, (m_timing_metadata.left_down_draw_frames_left > 0) ? GREEN : PURPLE);
    DrawRectangleLines(LEFT_UP_X_POS, RECEPT_Y_OFFSET, RECEPT_WIDTH, RECEPT_HEIGHT, (m_timing_metadata.left_up_draw_frames_left > 0) ? GREEN :  PURPLE);
    DrawRectangleLines(CENTER_X_POS, RECEPT_Y_OFFSET, RECEPT_WIDTH, RECEPT_HEIGHT, (m_timing_metadata.center_draw_frames_left > 0) ? GREEN :  PURPLE);
    DrawRectangleLines(RIGHT_DOWN_X_POS, RECEPT_Y_OFFSET, RECEPT_WIDTH, RECEPT_HEIGHT, (m_timing_metadata.right_down_draw_frames_left > 0) ? GREEN :  PURPLE);
    DrawRectangleLines(RIGHT_UP_X_POS, RECEPT_Y_OFFSET, RECEPT_WIDTH, RECEPT_HEIGHT, (m_timing_metadata.right_up_draw_frames_left > 0) ? GREEN :  PURPLE);

    auto& current_playing_chart = m_loaded_charts[m_current_chart_index_playing];

    if (m_timing_metadata.current_32nd_tick >= current_playing_chart.chart_length) {
        return;
    }

    if (m_timing_metadata.left_up_draw_frames_left > 0) {
        DrawTexture(m_assets.left_up_arrow_texture, LEFT_UP_X_POS + 10, RECEPT_Y_OFFSET + 10, WHITE);
        m_timing_metadata.left_up_draw_frames_left--;
    }

    if (m_timing_metadata.right_up_draw_frames_left > 0) {
        DrawTexture(m_assets.right_up_arrow_texture, RIGHT_UP_X_POS + 10, RECEPT_Y_OFFSET + 10, WHITE);
        m_timing_metadata.right_up_draw_frames_left--;
    }

    if (m_timing_metadata.center_draw_frames_left > 0) {
        DrawTexture(m_assets.center_arrow_texture, CENTER_X_POS + 10, RECEPT_Y_OFFSET + 10, WHITE);
        m_timing_metadata.center_draw_frames_left--;
    }

    if (m_timing_metadata.left_down_draw_frames_left > 0) {
        DrawTexture(m_assets.left_down_arrow_texture, LEFT_DOWN_X_POS + 10, RECEPT_Y_OFFSET + 10, WHITE);
        m_timing_metadata.left_down_draw_frames_left--;
    }

    if (m_timing_metadata.right_down_draw_frames_left > 0) {
        DrawTexture(m_assets.right_down_arrow_texture, RIGHT_DOWN_X_POS + 10, RECEPT_Y_OFFSET + 10, WHITE);
        m_timing_metadata.right_down_draw_frames_left--;
    }

    const note_t& current_note = current_playing_chart.notes[m_timing_metadata.current_32nd_tick];

    if ((current_note.note_id <= 0) || (current_note.note_id > 127)) {
        m_timing_metadata.left_up_draw_frames_left = 0;
        m_timing_metadata.right_down_draw_frames_left = 0;
        m_timing_metadata.center_draw_frames_left = 0;
        m_timing_metadata.left_down_draw_frames_left = 0;
        m_timing_metadata.right_down_draw_frames_left = 0;
        m_timing_metadata.right_up_draw_frames_left = 0;
        return;
    }

    switch (current_note.note_type) {
        case note_type_t::left_up: {
            m_timing_metadata.left_up_draw_frames_left = 5;
            m_timing_metadata.right_down_draw_frames_left = 0;
            m_timing_metadata.center_draw_frames_left = 0;
            m_timing_metadata.left_down_draw_frames_left = 0;
            m_timing_metadata.right_up_draw_frames_left = 0;
            break;
        };
        case note_type_t::right_up: {
            m_timing_metadata.right_up_draw_frames_left = 5;
            m_timing_metadata.left_up_draw_frames_left = 0;
            m_timing_metadata.right_down_draw_frames_left = 0;
            m_timing_metadata.center_draw_frames_left = 0;
            m_timing_metadata.left_down_draw_frames_left = 0;
            break;
        }
        case note_type_t::center: {
            m_timing_metadata.center_draw_frames_left = 5;
            m_timing_metadata.right_up_draw_frames_left = 0;
            m_timing_metadata.left_up_draw_frames_left = 0;
            m_timing_metadata.left_down_draw_frames_left = 0;
            m_timing_metadata.right_down_draw_frames_left = 0;
            break;
        }
        case note_type_t::left_down: {
            m_timing_metadata.left_down_draw_frames_left = 5;
            m_timing_metadata.right_up_draw_frames_left = 0;
            m_timing_metadata.left_up_draw_frames_left = 0;
            m_timing_metadata.center_draw_frames_left = 0;
            m_timing_metadata.right_down_draw_frames_left = 0;
            break;
        }
        case note_type_t::right_down: {
            m_timing_metadata.right_down_draw_frames_left = 5;
            m_timing_metadata.right_up_draw_frames_left = 0;
            m_timing_metadata.left_up_draw_frames_left = 0;
            m_timing_metadata.center_draw_frames_left = 0;
            m_timing_metadata.left_down_draw_frames_left = 0;
            break;
        }
        default: {
            m_timing_metadata.right_down_draw_frames_left = 0;
            m_timing_metadata.right_up_draw_frames_left = 0;
            m_timing_metadata.left_up_draw_frames_left = 0;
            m_timing_metadata.center_draw_frames_left = 0;
            m_timing_metadata.left_down_draw_frames_left = 0;
            break;
        }
    }

}

#endif
