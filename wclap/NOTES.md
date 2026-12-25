# ZL Splitter

A WCLAP port of [ZL Splitter](https://github.com/ZL-Audio/ZLSplitter) by zsliu98 (AGPL-3.0, release 0.4.0). It is not an official build.

Build: `scripts/build-port.sh ../zl-splitter` in `circuit-forge`. It needs the submodules `highway` and `zldsp_fft`, not `JUCE`.

## Outputs

As in the original there is one stereo input and two stereo outputs: "Output 1" (main) has left, mid, low, transient or peak, and
"Output 2" the rest. "Swap" exchanges them. Both ports are always there. A host that connects only the first gets the same signal on it
as with both. In a host that plays only the main output, half of the split isn't heard. With "Bypass" the input goes to output 1.

The sum of both outputs is the input, delayed by the reported latency (difference below 1e-7). "Low High" with "IIR" is the exception, as in
the original: its sum has all frequencies at their level, but with other phases.

## What works

Tried by script in the kit's test page, in Chromium, WebKit and Firefox:

- all six ways to split, all knobs, menus and buttons, the three curves (FFT, MAG, WAV) with their settings
- presets: saving, groups, importing, loading, also after reopening
- the settings with colours, and the size, also after reopening
- loading a state with the editor open, and editing, loading a state and reopening while the host runs no audio

The sound of the unchanged original with its own JUCE and of these sources with the kit's JUCE is identical to the bit in 725 renders:
all ways to split, blocks from 37 to 2048 samples, with and without output 2, 44.1 to 96 kHz, and parameters that change.
`module.wasm` differs from the original by at most 6e-7 in 107 renders of 30 s, and only in "Transient Steady" by more than 1e-7.
The reported latency is the measured one.

## What doesn't

- There is no mono version, as in the original.
- The original keeps settings and presets in files for all its instances. Here they are kept as long as the plugin is loaded, and
  beyond that only if the host gives the plugin a folder. A setting changed less than a second before the editor closes may be lost.
- The folder button of the presets imports files, as there is no folder to show. The folder button of the settings does nothing.
- Names of presets show gaps for characters outside of the fonts: these have Latin letters, but of Chinese and Japanese only the
  characters in the tooltips. The names themselves are kept.
- While the host runs no audio, a new latency (FIR, "Transient Steady") is reported with the next block, as in the original.

Not tested: the page in a native host, long sessions, touch.

## What was changed

- `PluginProcessor`: no editor with `ZLSPLITTER_HEADLESS`. `module.wasm` plays and has no editor, `ui.wasm` holds a second processor
  that is only edited and shown.
- `controller`: the latency is known after `prepare()`. The original reported 0 until the first block.
- `PluginProcessor`, `controller_attach.cpp`: a `nan` in a damaged state is replaced by the parameter's default, and values that aren't
  finite never reach the filters. They silenced the original for good, or put such samples into its outputs.
- `top_panel`: the menu of the split type lost a choice now and then, when the display was updated before the choice had arrived.
- `worker_thread.hpp`, `curve_panel`: the thread that calculates the curves runs from the message loop with `ZLSPLITTER_NO_THREADS`.
- `logo_panel.cpp`: the name in place of the logos with `ZLSPLITTER_TEXT_LOGO`.
- `preset_browser`: importing files with `ZLSPLITTER_IMPORT_PRESETS`. Presets and groups whose names start with `~` were written outside
  of the presets' folder.
- `compact_combobox`, `item_tooltip.hpp`: tooltips of menu items without the author's changes to JUCE.

## Licences

- The logos of ZL Audio and of ZL Splitter aren't covered by the AGPL, says the README. They are left out.
- Inter is under the OFL. Its subset is ASCII only: the translated tooltips use a subset of Noto Sans SC (OFL).
- The README credits Material Symbols (Apache-2.0) without saying for which icons.
- `licenses/` has the notice of Jukka Suomela's median filter (MIT). It stays in the bundle, although the splitter of transients
  now calculates its medians another way.
