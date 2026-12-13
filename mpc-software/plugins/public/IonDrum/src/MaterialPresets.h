// Original synthesized sounds, tuned from broad spectral and envelope observations.
#pragma once
#include "FMEngine.h"

namespace ion {
inline int glassRoomMaterial(int pad)
{
    if (pad == 8) return 1;  // Elastic body
    if (pad == 12) return 2; // Struck metal
    return 0;
}

inline void tuneGlassRoomPercussion(int pad, Raw& raw, bool deepTom = false)
{
    struct Sound {
        int pad, algorithm;
        float pitch, tone, shape, feedback, bend, decay, drive, level, pan;
        std::array<float, Ops> frequency, gain, duration;
    };
    static constexpr Sound sounds[] = {
        {8, 0, -14, 26, 26, 5, 22, 180, 14, -6, -16,
         {0, 340, 0, 0, 0, 0}, {95, 32, 0, 0, 0, 0}, {180, 32, 0, 0, 0, 0}},
        {9, 3, 0, 38, 0, 6, 1, 220, 29, -7, 22,
         {525, 1747, 1510, 2900, 0, 0}, {89, 42, 34, 46, 0, 0}, {195, 19, 74, 12, 0, 0}},
        {12, 3, -2, 60, 0, 19, 0, 330, 31, -8, -28,
         {413, 2110, 2360, 4360, 3905, 5090}, {83, 58, 75, 56, 48, 37}, {290, 34, 168, 25, 20, 16}},
        {13, 6, 0, 0, 0, 0, 0, 940, 3, -5, 19,
         {669, 1341, 1867, 2574, 3691, 4890}, {90, 32, 44, 26, 18, 9}, {730, 480, 510, 300, 135, 45}},
        {14, 0, 3, 44, 0, 3, 0, 920, 24, -1, 5,
         {0, 379, 0, 611, 1670, 2410}, {100, 23, 63, 24, 77, 73}, {870, 32, 512, 29, 66, 23}},
    };
    for (const auto& sound : sounds) {
        if (pad != sound.pad) continue;
        raw[30] = sound.algorithm;
        raw[Pitch] = sound.pitch;
        raw[Tone] = sound.tone;
        raw[Shape] = sound.shape;
        raw[Feedback] = sound.feedback;
        raw[Bend] = sound.bend;
        raw[Decay] = sound.decay;
        raw[Drive] = sound.drive;
        raw[Level] = sound.level;
        raw[Pan] = sound.pan;
        raw[Attack] = 0.15f;
        raw[Punch] = 85;
        raw[Noise] = 0;
        raw[Metal] = pad == 12 ? 68 : 0;
        raw[Filter] = 15500;
        raw[Send] = 0;
        for (int n = 0; n < Ops; ++n) {
            raw[op(n, Enabled)] = sound.gain[n] > 0;
            raw[op(n, Mode)] = sound.frequency[n] > 0;
            raw[op(n, Fixed)] = std::max(20.f, sound.frequency[n]);
            raw[op(n, Ratio)] = 1;
            raw[op(n, OpLevel)] = sound.gain[n];
            raw[op(n, OpAttack)] = 0.15f;
            raw[op(n, OpDecay)] = std::max(10.f, sound.duration[n]);
            raw[op(n, Velocity)] = 55;
            raw[op(n, Wave)] = 0;
        }
        if (pad == 14) {
            // OP1 and OP3 sustain the low body. OP5/OP6 form a separate
            // detuned collision whose envelope ends before the body does.
            raw[Attack] = 0.65f;
            raw[Filter] = 11200;
            raw[op(0, OpAttack)] = 1.7f;
            raw[op(2, OpAttack)] = 1.15f;
            raw[op(2, Ratio)] = 1.58f;
            raw[op(4, Wave)] = 1;
            for (int n : {1, 3, 4, 5}) raw[op(n, Velocity)] = 90;
            if (deepTom) {
                raw[Pitch] = -1;
                raw[Decay] = 1170;
                raw[op(0, OpDecay)] = 1060;
                raw[op(2, OpDecay)] = 590;
                raw[op(4, Fixed)] = 1171;
                raw[op(5, Fixed)] = 1861;
            }
        }
        return;
    }
}
}
