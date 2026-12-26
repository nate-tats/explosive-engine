# Explosive Engine - Notes

My goal is to build an audio engine from scratch. I am hoping to learn more about C++, audio programming, and sofware development principles. I would like to have the ability to build something on top of it. The idea I had in mind was to build a web browser version of one of my Pure Data projects. 

## Audio logic - translating myWaveForm.pd

This Pd patch does the sound generation. Its input is message data containing a fundamental frequency and waveform type (For now let's say sine, square, and triangle options). Its output is continuous audio samples.

The important intermediate object is a bank of oscillators (how many TBD). A good way to implement each oscillator object is a struct storing frequency + phase + amplitude, and also references a sine lookup table. A member function should for each sample, iterate the phase forward and interpolate from the lookup table for the given buffer length. The oscillator should be able to smoothly change its parameters over some length of time.

One function upon message input should:
1. Calculate the harmonic frequencies, relative phases and relative amplitudes.
2. Feed these to the oscillator bank.

Another function when a buffer is needed, should force each oscillator to add to a shared output buffer in order. This seems optimal.