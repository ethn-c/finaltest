#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

#define GRAIN_BUFFER (AUDIO_BLOCK_SAMPLES * 8)
#define CHORUS_BUFFER (AUDIO_BLOCK_SAMPLES * 8)

// GUItool: begin automatically generated code
AudioInputI2S            i2sIn;           //xy=211,310
AudioEffectBitcrusher    bitcrusher;    //xy=476,230
AudioEffectGranular      granular;
AudioEffectChorus        chorus;
AudioMixer4              mixer;         //xy=712,309
AudioOutputI2S           i2sOut;           //xy=886,373
AudioConnection          patchCord1(i2sIn, 0, mixer, 0); // Input straight to Mixer Channel 0 here
AudioConnection          patchCord2(i2sIn, 0, granular, 0); // Input goes through granular
AudioConnection          patchCord3(granular, 0, chorus, 0); // Granular to Chorus
AudioConnection          patchCord4(chorus, 0, bitcrusher, 0); // Chorus to Bitcrusher
AudioConnection          patchCord5(bitcrusher, 0, mixer, 1); // Bitcrusher to Mixer Channel 1
AudioConnection          patchCord6(mixer, 0, i2sOut, 0);
AudioConnection          patchCord7(mixer, 0, i2sOut, 1);
AudioControlSGTL5000     audioControl;     //xy=412,501
// GUItool: end automatically generated code

int16_t grainBuffer[GRAIN_BUFFER];
int16_t chorusBuffer[CHORUS_BUFFER];

int chorusPotPin = A16;
int bitcrusherPotPin = A17;

int buttonPin = 24;
int pitchSwitchPin = 25;

int bitcrushingAmount = 0;
int voiceAmount = 0;

void setup() {
  // put your setup code here, to run once:
  AudioMemory(12);
  audioControl.enable();
  audioControl.volume(0.5);
  audioControl.inputSelect(AUDIO_INPUT_LINEIN); // Start audio Input
  audioControl.inputLevel(2.0);
  Serial.begin(9600);
  granular.begin(grainBuffer, GRAIN_BUFFER);
  chorus.begin(chorusBuffer, CHORUS_BUFFER, 4);
}

void loop() {
  octaveSwitch();
  mixer.gain(0, !digitalRead(24)); // Momentary button reading pin 24 to switch between mixer channels
  mixer.gain(1, digitalRead(24));
  bitcrushingAmount = map(analogRead(bitcrusherPotPin), 0, 1023, 1, 16); // Mapping bitcrusher onto pot
  voiceAmount = map(analogRead(chorusPotPin), 0, 1023, 1, 4); // Mapping chorus onto pot
  bitcrusher.bits(bitcrushingAmount);
  chorus.voices(voiceAmount);
  delay(10);
  Serial.println(bitcrushingAmount);
}

void octaveSwitch() {
  if(digitalRead(pitchSwitchPin) == HIGH) {
    granular.setSpeed(4.0); // Two octaves up
    granular.beginPitchShift(20);
  }
  else {
    granular.setSpeed(2.0); // One octave up
    granular.beginPitchShift(20);
  }
}

