#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout
DriveTrimProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "drive", 1 },
        "Drive",
        juce::NormalisableRange<float> (-24.0f, 24.0f, 0.01f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    return layout;
}

DriveTrimProcessor::DriveTrimProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
    driveParam = apvts.getRawParameterValue ("drive");
}

void DriveTrimProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec {
        sampleRate,
        (juce::uint32) samplesPerBlock,
        (juce::uint32) getTotalNumOutputChannels()
    };

    inputGain.prepare (spec);
    outputGain.prepare (spec);

    // Ramp over ~20 ms so knob moves don't zipper.
    inputGain.setRampDurationSeconds (0.02);
    outputGain.setRampDurationSeconds (0.02);
}

bool DriveTrimProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == out;
}

void DriveTrimProcessor::updatePeakAtomic (std::atomic<float>& atomicPeak, float blockPeak)
{
    float current = atomicPeak.load (std::memory_order_relaxed);
    while (blockPeak > current
           && ! atomicPeak.compare_exchange_weak (current, blockPeak, std::memory_order_relaxed))
    {
    }
}

void DriveTrimProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                       juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    const auto inputBlockPeak = buffer.getMagnitude (0, buffer.getNumSamples());
    updatePeakAtomic (inputPeak, inputBlockPeak);
    if (inputBlockPeak >= 1.0f)
        inputClipped.store (true, std::memory_order_relaxed);

    const float drive = driveParam->load();

    inputGain.setGainDecibels  (drive);
    outputGain.setGainDecibels (-drive);   // exact inverse -> unity through-level

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> ctx (block);

    inputGain.process (ctx);

    // ---- nonlinear stage goes here ----
    // Nothing here == bit-identical passthrough. Drop your clipper in:
    //
    // for (size_t ch = 0; ch < block.getNumChannels(); ++ch)
    // {
    //     auto* d = block.getChannelPointer (ch);
    //     for (size_t i = 0; i < block.getNumSamples(); ++i)
    //         d[i] = std::tanh (d[i]);
    // }
    // -----------------------------------

    outputGain.process (ctx);

    const auto outputBlockPeak = buffer.getMagnitude (0, buffer.getNumSamples());
    updatePeakAtomic (outputPeak, outputBlockPeak);
    if (outputBlockPeak >= 1.0f)
        outputClipped.store (true, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* DriveTrimProcessor::createEditor()
{
    return new DriveTrimEditor (*this);
}

void DriveTrimProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void DriveTrimProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DriveTrimProcessor();
}
