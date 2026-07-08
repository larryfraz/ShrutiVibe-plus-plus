#include "ShrutiMapper.h"

#include <cmath>

double ShrutiMapper::getFrequencyForMidiNote(int midiNote, double baseFrequency, int rootMidiNote)
{
    const auto relativeNote = midiNote - rootMidiNote;
    const auto octave = static_cast<int>(std::floor(relativeNote / 22.0));
    const auto shrutiIndex = ((relativeNote % 22) + 22) % 22;

    return baseFrequency * std::pow(2.0, octave) * shrutiRatios[static_cast<size_t>(shrutiIndex)];
}
