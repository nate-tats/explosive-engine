# Explosive Engine - Notes

My goal is to build an audio engine from scratch. I am hoping to learn more about C++, audio programming, and sofware development principles. I would like to have the ability to build something on top of it. The idea I had in mind was to build a web browser version of one of my Pure Data projects. 

## Audio logic - translating myWaveForm.pd

This Pd patch does the sound generation. Its input is message data containing a fundamental frequency and waveform type (For now let's say sine, square, and triangle options). Its output is continuous audio samples.

The important intermediate object is a bank of oscillators (how many TBD). A good way to implement each oscillator object is a struct storing frequency + phase + amplitude, and also references a sine lookup table. A member function should for each sample, iterate the phase forward and interpolate from the lookup table for the given buffer length. The oscillator should be able to smoothly change its parameters over some length of time.

One function upon message input should:
1. Calculate the harmonic frequencies, relative phases and relative amplitudes.
2. Feed these to the oscillator bank.

Another function when a buffer is needed, should force each oscillator to add to a shared output buffer in order. This seems optimal.

## Markov logic - translating myMarkov.pd

The pseudo Markov Chain has 48 states - four chord qualities combined with twelve chord roots. The next chord depends only on the quality of the current chord, giving a 4 x 48 transition matrix. For now let's make this transition matrix constant.
Let's write a function get_next_state that uses std::random and the matrix to give the next chord (int between 0 and 47);
Another function needs to take that output and calculate frequency values for the chords.

A separate object should be a ChordPlayer. It owns an oscillator for each note, and has a method that processes a block.
I will implement this as an std::array of Oscillators with a constant size. Another method (prepare) needs to take in a vector of frequencies, assign to oscillators accordingly, and keep the number so that it does not call the process method of other inactive oscillators.

The master object should hold everything and manage the timing of chord movement (random for now).

## CMake

I am learning about how to use CMake for the first time, it is quite interesting.
Basically you include target libraries and executables, and specify the source files, where to look for include headers, which libraries to link, and other fun compiling/linking options.
The big point to remember at least for me is PRIVATE vs PUBLIC. Making a target configuration PUBLIC passes it on to all other targets that link to it. From there one should be able to reason out the rest of the syntax.