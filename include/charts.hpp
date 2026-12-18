#ifndef CHARTS_HPP
#define CHARTS_HPP

#include <assets_t.hpp>
#include <cstring>
#include <cstdint>
#include <iostream>

using chart_id_t = uint16_t;
using midi_note_id_t = int32_t;

enum note_type_t : int32_t {
    left_down = 0,
    left_up = 1,
    center = 2,
    right_down = 3,
    right_up = 4
};

struct note_t {
    midi_note_id_t note_id;
    note_type_t note_type;
};

static constexpr char* IN_GAME_CHARTS[] = {
    "C scale",
    "Faster C scale"
};

static constexpr size_t CHARTS_SIZE{2};

struct chart_t {
    chart_id_t chart_id;
    size_t chart_length; // a length of 32 means a division of 32 thirty-second notes...
    double bpm;
    note_t* notes; // none is equivalent to rest each note has a resolution of 32nd of a beat
};

void initialize_chart(size_t length, chart_t& new_chart) {
    new_chart.chart_length = length;
    new_chart.notes = new note_t[length];
    memset(new_chart.notes, 0, new_chart.chart_length * sizeof(note_t));
}

void free_chart(chart_t& chart) {
    chart.chart_length = 0;
    delete[] chart.notes;
    chart.notes = nullptr;
}

void on_playing_chart(const chart_t& current_playing_chart, uint16_t current_32nd_tick, assets_t& global_assets) {

    if (current_32nd_tick >= current_playing_chart.chart_length) {
        return;
    }

    const midi_note_id_t& current_note = current_playing_chart.notes[current_32nd_tick].note_id;

    if ((current_note <= 0) || (current_note > 127)) {
        return;
    }

    auto& current_sound = global_assets.note_sounds[current_note];

    if (IsSoundPlaying(current_sound)) {
        return;
    }

    PlaySound(current_sound);
}

#endif