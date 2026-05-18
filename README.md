# local-mesh-composer

**AI-powered MIDI composition plugin for DAWs—analyze your project patterns and generate complementary arrangements instantly.**

## What is this?

local-mesh-composer is a VST3/AU plugin that bridges the gap between audio analysis and creative composition. Load your existing music project, and the plugin analyzes rhythmic and harmonic patterns to suggest and generate new MIDI layers that complement your arrangement. It's built on JUCE and works natively in FL Studio, Ableton Live, and Logic Pro, eliminating manual arrangement work and speeding up the composition process.

## Features

- **Pattern Analysis** – Detects melodic motifs, chord progressions, and rhythmic structures in your DAW project
- **Intelligent MIDI Generation** – Proposes complementary arrangements based on detected patterns
- **Multi-DAW Support** – VST3 and AU plugin formats for FL Studio, Ableton Live, and Logic Pro
- **Real-time Preview** – Hear suggested arrangements before committing to your session
- **Freemium Model** – Free tier generates 4-bar loops; Pro unlock ($39) enables unlimited length + full MIDI export
- **Built-in License Management** – Seamless one-time purchase activation via Stripe

## Quick Start

### Installation

1. **Clone the repository:**
   ```bash
   git clone https://github.com/yourusername/local-mesh-composer.git
   cd local-mesh-composer
   ```

2. **Install dependencies:**
   ```bash
   # Build with CMake
   mkdir build && cd build
   cmake ..
   make
   ```

3. **Install the plugin:**
   - **macOS (AU):** Copy `.component` to `~/Library/Audio/Plug-Ins/Components/`
   - **Windows/Linux (VST3):** Copy `.vst3` to your DAW's plugin folder

4. **Configure licensing (optional):**
   ```bash
   cp .env.example .env
   # Add your Stripe API keys to .env
   ```

### Usage

1. Open your DAW and instantiate local-mesh-composer on an empty MIDI track
2. Select an audio or MIDI track in your project for analysis
3. Click **Analyze** to detect patterns
4. Review suggested arrangements in the preview panel
5. Click **Generate** to create MIDI clips
6. Export or drag into your arrangement

**Example workflow:**
```
Project contains: 4-bar drums + bass loop
→ Analyze patterns
→ Plugin suggests: complementary pad, melody counter-line
→ Generate both as MIDI
→ Customize and arrange
```

## Tech Stack

- **Framework:** JUCE (C++)
- **Plugin Formats:** VST3, AU
- **Pattern Analysis:** Custom spectral/onset detection algorithms
- **Licensing:** Python + Stripe webhooks
- **Build System:** CMake
- **License Key Generation:** scripts/generate_license_key.py
- **Monetization Backend:** scripts/stripe_webhook_handler.py

## Licensing & Monetization

- **Free Tier:** 4-bar loop generation, no export
- **Pro ($39 one-time):** Unlimited length, MIDI export, priority updates
- License keys generated server-side and validated offline in the plugin

See [MONETIZATION.md](MONETIZATION.md) for full payment flow and webhook documentation.

## License

MIT License – See [LICENSE](LICENSE) for details.

---

**Questions?** Open an issue or check [OVERVIEW.md](OVERVIEW.md) for architecture details.