#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class DriveTrimProcessor : public juce::AudioProcessor
{
public:
    DriveTrimProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override  { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;

    float getAndResetInputPeak()   { return inputPeak.exchange (0.0f, std::memory_order_relaxed); }
    float getAndResetOutputPeak()  { return outputPeak.exchange (0.0f, std::memory_order_relaxed); }
    bool  getAndResetInputClip()   { return inputClipped.exchange (false, std::memory_order_relaxed); }
    bool  getAndResetOutputClip()  { return outputClipped.exchange (false, std::memory_order_relaxed); }

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    static void updatePeakAtomic (std::atomic<float>& atomicPeak, float blockPeak);

    std::atomic<float>* driveParam = nullptr;
    juce::dsp::Gain<float> inputGain, outputGain;

    std::atomic<float> inputPeak { 0.0f }, outputPeak { 0.0f };
    std::atomic<bool>  inputClipped { false }, outputClipped { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DriveTrimProcessor)
};
