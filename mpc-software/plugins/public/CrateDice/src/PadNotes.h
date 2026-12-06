// Incoming notes follow MPC Notes / C Major from A1 (C0, MIDI24).
#pragma once
namespace crate {
inline constexpr int padForNote(int note,int layout){
    if(layout==1)return note>=36&&note<52?note-36:-1;
    constexpr int notes[]={24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50};
    for(int pad=0;pad<16;++pad)if(notes[pad]==note)return pad;
    return -1;
}
inline constexpr int noteForPad(int pad,int layout){if(pad<0||pad>=16)return -1;for(int note=0;note<128;++note)if(padForNote(note,layout)==pad)return note;return -1;}
}
