/*
    What the editor (ui.wasm) and the engine (module.wasm) exchange beside parameters and states. Both hold a complete
    PluginProcessor, but the editor's never plays.

        file        both           the user's files in the original's folder: settings (ui.xml) and presets, see
                                   wclap_juce/file_sync.h. To the module when the user changes them, back when a page opens
        ready       module -> UI   empty, when a page opens, after the files
        engine      module -> UI   Engine: format and state of the analyser, when it changes, before the samples it applies to
        outputs     module -> UI   AudioHeader and samples: the two outputs, which the curves read, while audio runs
        view        UI -> module   na_parameters_, the values in the state that aren't parameters of the host

    Everything here runs on the main thread.
*/

#pragma once

#include "PluginProcessor.hpp"

#include <wclap_juce/file_sync.h>
#include <wclap_juce/protocol.h>

#include <cstring>

namespace zl_sync
{
enum Frame : uint8_t
{
    kFile = juce::webclap::protocol::firstPluginType,
    kReady,
    kEngine,
    kOutputs,
    kView
};

struct Engine
{
    double sampleRate; // 0 before the plugin is activated
    uint32_t maxBlockSize;
    uint32_t generation; // of the analyser: a new one starts the curves again

    bool operator== (const Engine&) const = default;
};

/** Followed by the samples (float) of every channel that is `sent`. */
struct AudioHeader
{
    static constexpr uint32_t maxChannels = 4; // output 1 and output 2
    static constexpr uint8_t silent = 0xff, sent = 0xfe; // or the number of an earlier channel that is the same

    double sampleRate;
    uint32_t numSamples;
    uint8_t channels[maxChannels];
    uint8_t unused[4];
};

/** False if the frame is damaged. */
template <typename T>
bool read (const void* data, size_t size, T& value)
{
    static_assert (std::is_trivially_copyable_v<T>);
    if (size != sizeof (T))
        return false;
    std::memcpy (&value, data, sizeof (T));
    return true;
}

using View = std::vector<float>;

/** na_parameters_ in the order both sides create them. */
inline std::vector<juce::RangedAudioParameter*> getViewParameters (PluginProcessor& p)
{
    std::vector<juce::RangedAudioParameter*> parameters;
    for (auto* parameter : p.dummy_processor_.getParameters())
        if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*> (parameter);
            ranged != nullptr && p.na_parameters_.getParameter (ranged->paramID) == ranged)
            parameters.push_back (ranged);
    return parameters;
}

/** The original's, see state/property.hpp and preset_browser.cpp. */
inline juce::File getUserFolder()
{
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory).getChildFile ("ZL Audio").getChildFile (JucePlugin_Name);
}
} // namespace zl_sync
