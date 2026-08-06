/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
GainPluginV2AudioProcessorEditor::GainPluginV2AudioProcessorEditor (GainPluginV2AudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    gainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    gainSlider.setRange (0.0, 1.0);
    gainSlider.setValue (0.5);
    gainSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);

    gainSlider.onValueChange = [this]
    {
        audioProcessor.gainParam->setValueNotifyingHost ((float) gainSlider.getValue());
    };

    addAndMakeVisible (gainSlider);

    setSize (400, 300);
}

GainPluginV2AudioProcessorEditor::~GainPluginV2AudioProcessorEditor()
{
}

//==============================================================================
void GainPluginV2AudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("", getLocalBounds(), juce::Justification::centred, 1);
}

void GainPluginV2AudioProcessorEditor::resized()
{
    
    gainSlider.setBounds (getLocalBounds().reduced (40));
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}
