#pragma once

enum class TuningType
{
    Shruti22 = 0,
    FiveLimit,
    FourTET,
    TwelveTET,
    NineteenTET,
    TwentyFourTET,
    Pythagorean
};

class TuningSystem final
{
public:
    static TuningType fromParameterValue(float value);
    static double getFrequency(TuningType type, int midiNote, double baseFrequency, int rootMidiNote = 60);

private:
    static double equalTemperament(int divisions, int midiNote, double baseFrequency, int rootMidiNote);
    static double ratioScaleFrequency(const double* ratios,
                                      int ratioCount,
                                      int midiNote,
                                      double baseFrequency,
                                      int rootMidiNote);
};
