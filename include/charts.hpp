#ifndef CHARTS_HPP
#define CHARTS_HPP

#include <cstring>
#include <cstdint>

using chart_id_t = uint16_t;
using midi_note_id_t = int32_t;

static constexpr char* IN_GAME_CHARTS[] = {
    "Arabian Riff",
    "C scale",
    "Faster C scale"
};

// Charts amd their interface and format will be placed here

struct note_t {
    midi_note_id_t midi_note_id;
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
    memset(&new_chart, 0, length * sizeof(chart_t));
}

void free_chart(chart_t& chart) {
    chart.chart_length = 0;
    delete[] chart.notes;
    chart.notes = nullptr;
}

void initialize_charts(size_t number_of_charts, chart_t* charts) {
    charts = new chart_t[number_of_charts];
    //TODO: Setup charts
}

void deinitlize_charts(chart_t* charts) {
    if (nullptr == charts) {
        return;
    }
    delete[] charts;
}

void on_playing_chart(const chart_t* current_playing_chart, uint16_t current_tick) { // tick is 1/32 of a bar or beat
    if (nullptr == current_playing_chart) {
        return;
    }
    if (current_tick >= current_playing_chart->chart_length) {
        return;
    }
    if (is_rest(current_playing_chart->notes[current_tick])) {
        return;
    }

}

#endif