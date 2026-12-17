#ifndef CHARTS_HPP
#define CHARTS_HPP

#include <assets_t.hpp>
#include <cstring>
#include <cstdint>

using chart_id_t = uint16_t;
using midi_note_id_t = int32_t;

static constexpr char* IN_GAME_CHARTS[] = {
    "C scale",
    "Faster C scale"
};

static constexpr size_t CHARTS_SIZE{2};

// Charts amd their interface and format will be placed here

struct note_t {
    midi_note_id_t midi_note_id;
    size_t note_length; // if 5 for example the length of a note is 5/32 of a beat
};

static constexpr bool is_rest(const note_t& note) {
    return note.midi_note_id < 0;
}

struct chart_t {
    size_t chart_length; // a length of 32 means a division of 32 thirty-second notes...
    double bpm;
    chart_id_t chart_id;
    note_t* notes; // none is equivalent to rest each note has a resolution of 32nd of a beat
};

void initialize_chart(size_t length, chart_t& new_chart) {
    new_chart.chart_length = length;
    new_chart.notes = new note_t[length];
    memset(new_chart.notes, 0, new_chart.chart_length * sizeof(new_chart));
}

void free_chart(chart_t& chart) {
    chart.chart_length = 0;
    delete[] chart.notes;
    chart.notes = nullptr;
}

void on_playing_chart(const chart_t* current_playing_chart, uint16_t current_32nd_tick, assets_t& global_assets) { // tick is 1/32 of a bar or beat
    if (nullptr == current_playing_chart) {
        return;
    }
    if (current_32nd_tick >= current_playing_chart->chart_length) {
        return;
    }
    const note_t& current_note = current_playing_chart->notes[current_32nd_tick];
    if (is_rest(current_note)) {
        return;
    }

    PlaySound(global_assets.note_sounds[current_note.midi_note_id]);
}

#endif