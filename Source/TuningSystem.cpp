#include "TuningSystem.h"

#include "ShrutiMapper.h"

#include <array>
#include <cmath>

namespace
{
constexpr std::array<double, 12> fiveLimitRatios {
    1.0,
    16.0 / 15.0,
    9.0 / 8.0,
    6.0 / 5.0,
    5.0 / 4.0,
    4.0 / 3.0,
    45.0 / 32.0,
    3.0 / 2.0,
    8.0 / 5.0,
    5.0 / 3.0,
    9.0 / 5.0,
    15.0 / 8.0
};

constexpr std::array<double, 12> pythagoreanRatios {
    1.0,
    256.0 / 243.0,
    9.0 / 8.0,
    32.0 / 27.0,
    81.0 / 64.0,
    4.0 / 3.0,
    729.0 / 512.0,
    3.0 / 2.0,
    128.0 / 81.0,
    27.0 / 16.0,
    16.0 / 9.0,
    243.0 / 128.0
};
}

TuningType TuningSystem::fromParameterValue(float value)
{
    const auto index = static_cast<int>(std::round(value));

    if (index < static_cast<int>(TuningType::Shruti22)
        || index > static_cast<int>(TuningType::Pythagorean))
        return TuningType::Shruti22;

    return static_cast<TuningType>(index);
}

double TuningSystem::getFrequency(TuningType type,
                                  int midiNote,
                                  double baseFrequency,
                                  int rootMidiNote)
{
    switch (type)
    {
        case TuningType::Shruti22:
            return ShrutiMapper::getFrequencyForMidiNote(midiNote, baseFrequency, rootMidiNote);

        case TuningType::FiveLimit:
            return ratioScaleFrequency(fiveLimitRatios.data(),
                                       static_cast<int>(fiveLimitRatios.size()),
                                       midiNote,
                                       baseFrequency,
                                       rootMidiNote);

        case TuningType::FourTET:
            return equalTemperament(4, midiNote, baseFrequency, rootMidiNote);

        case TuningType::TwelveTET:
            return equalTemperament(12, midiNote, baseFrequency, rootMidiNote);

        case TuningType::NineteenTET:
            return equalTemperament(19, midiNote, baseFrequency, rootMidiNote);

        case TuningType::TwentyFourTET:
            return equalTemperament(24, midiNote, baseFrequency, rootMidiNote);

        case TuningType::Pythagorean:
            return ratioScaleFrequency(pythagoreanRatios.data(),
                                       static_cast<int>(pythagoreanRatios.size()),
                                       midiNote,
                                       baseFrequency,
                                       rootMidiNote);
    }

    return ShrutiMapper::getFrequencyForMidiNote(midiNote, baseFrequency, rootMidiNote);
}

double TuningSystem::equalTemperament(int divisions,
                                      int midiNote,
                                      double baseFrequency,
                                      int rootMidiNote)
{
    return baseFrequency * std::pow(2.0, (midiNote - rootMidiNote) / static_cast<double>(divisions));
}

double TuningSystem::ratioScaleFrequency(const double* ratios,
                                         int ratioCount,
                                         int midiNote,
                                         double baseFrequency,
                                         int rootMidiNote)
{
    const auto relativeNote = midiNote - rootMidiNote;
    const auto octave = static_cast<int>(std::floor(relativeNote / static_cast<double>(ratioCount)));
    const auto note = ((relativeNote % ratioCount) + ratioCount) % ratioCount;

    return baseFrequency * std::pow(2.0, octave) * ratios[note];
}
