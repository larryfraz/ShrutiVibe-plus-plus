#pragma once

#include <array>

class ShrutiMapper final
{
public:
    static double getFrequencyForMidiNote(int midiNote, double baseFrequency, int rootMidiNote = 60);

private:
    static constexpr std::array<double, 22> shrutiRatios {
        1.0,
        256.0 / 243.0,
        16.0 / 15.0,
        10.0 / 9.0,
        9.0 / 8.0,
        32.0 / 27.0,
        6.0 / 5.0,
        5.0 / 4.0,
        81.0 / 64.0,
        4.0 / 3.0,
        27.0 / 20.0,
        45.0 / 32.0,
        729.0 / 512.0,
        3.0 / 2.0,
        128.0 / 81.0,
        8.0 / 5.0,
        5.0 / 3.0,
        27.0 / 16.0,
        16.0 / 9.0,
        9.0 / 5.0,
        15.0 / 8.0,
        243.0 / 128.0
    };
};
