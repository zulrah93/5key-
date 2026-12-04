#ifndef CHARTS_HPP
#define CHARTS_HPP

#include <string>
#include <optional>

using chart_id_t = uint16_t;

static constexpr std::string IN_GAME_CHARTS[] = {
    "Arabian Riff",
    "Mary Had A Little Lamb"
};

// Charts amd their interface and format will be placed here

struct note_t {
    double frequency;
    size_t sample_length;
    uint32_t sample_rate;
};

static constexpr bool is_rest(const note_t& note) const {
    return note.frequency == 0.0 && note.sample_length == 0 && note.sample_rate == 0;
}

struct chart_t {
    size_t chart_length;
    double bpm;
    chart_id_t chart_id;
    note_t* notes; // none is equivalent to rest
};

void initialize_chart(size_t length, chart_t& new_chart) {
    new_chart.chart_length = length;
    new_chart.notes = new note_t[length];
    memset(new_chart, 0, length * sizeof(chart_t));
}

void free_chart(chart_t& chart) {
    chart.chart_length = 0;
    delete[] chart.notes;
    chart.notes = nullptr;
}

#endif